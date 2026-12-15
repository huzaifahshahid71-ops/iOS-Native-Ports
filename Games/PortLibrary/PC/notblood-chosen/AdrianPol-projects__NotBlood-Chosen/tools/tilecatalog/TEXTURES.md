# Blood textures by what they look like (tile ids)

A guide for making maps, by hand or with an AI ([AI_PROMPT.md](../mapeditor/AI_PROMPT.md)): the tile
number to type for `wallPic`, `floorPic`, `ceilPic`, `doorPic` and `skyPic`, sorted by what the picture
shows. Size is width x height in pixels. 64x64 and 128x128 tiles repeat well on walls, floors and
ceilings; 64x128 tiles are usually wall pieces with a top and a bottom (door frames, wall bottoms, windows).

To see the pictures, make the catalog from your own Blood files (nothing of Blood is in this repository):

    python3 -I make_tile_catalog.py <folder with TILES000-017.ART> <BLOOD.RFF> <out folder>

It writes `sheets/TEXTURES_1.png ...` (only the textures, number under each picture),
`sheets/TILES000.png ... TILES017.png` (all 4417 tiles, sprites and signs included), `tiles.tsv` and
`index.html`. The descriptions below were written from those sheets.

## Stone walls
| id | size | looks like |
|---|---|---|
| 0 | 64x64 | grey stone blocks (castle wall) |
| 4 | 64x64 | grey stone blocks, rougher |
| 3 | 64x64 | grey stone blocks with a dirty bottom |
| 89 | 128x128 | grey stone wall panel |
| 110 | 128x128 | dark rough cobblestone wall |
| 111 | 64x128 | dark cobblestone strip |
| 274 | 64x64 | dark rough rock |
| 275 | 64x64 | dark gravel rock |
| 276 | 64x64 | grey cobbles |
| 277 | 128x128 | dark round cobbles |
| 288 | 64x64 | grey round stones |
| 289 | 128x128 | dark stone wall |
| 357 | 128x128 | grey stones with mortar |
| 411 | 128x128 | grey-green flagstones |
| 413 | 128x128 | grey stone with green moss |
| 415 | 128x128 | grey cobbles with orange mortar |
| 421 | 128x128 | small grey bricks |
| 424 | 128x128 | grey bricks |
| 427 | 128x128 | big grey stone blocks |
| 538 | 128x128 | grey rock wall |
| 2473 | 128x128 | grey cobbles, snow on top |
| 2492 | 64x128 | grey stone column/strip |
| 2496 | 128x128 | grey flagstones in light mortar |

## Brick
| id | size | looks like |
|---|---|---|
| 47 | 64x64 | red brick panel in a wooden frame |
| 90 | 64x64 | brown bricks |
| 91 | 128x128 | brown bricks |
| 180 | 64x128 | red brick, dark |
| 181 | 64x64 | red brick |
| 182 | 64x64 | bright red brick |
| 383 | 64x64 | red brick |
| 384 | 64x128 | red brick with a lit window |
| 385 | 64x64 | brown brick |
| 414 | 128x128 | broken plaster over brick |
| 2455 | 128x128 | red brick with snow |

## Wood
| id | size | looks like |
|---|---|---|
| 15 | 64x64 | light wood planks (vertical) |
| 20, 21 | 64x64 | dark wooden wall panels |
| 34 | 64x64 | dark reddish wood |
| 67 | 64x64 | wooden planks (horizontal) |
| 95 | 128x128 | wooden boards with a diagonal brace |
| 105 | 64x64 | wooden panel grid |
| 170 | 128x128 | dark wooden planks |
| 177 | 64x64 | dark wood strips |
| 178 | 64x64 | wooden boards |
| 250 | 64x64 | light wooden floor boards |
| 256 | 128x128 | wooden planks (horizontal), good floor |
| 373 | 64x64 | wood grain / bark |
| 377 | 64x64 | wooden roof shingles |
| 390 | 64x64 | plain brown wood |
| 433 | 64x64 | brown wood |
| 452, 462 | 64x64 | wooden crate side |
| 456 | 64x64 | grey crate side |
| 504 | 128x128 | wooden planks, dark |
| 514 | 64x64 | twigs / bark |
| 2474 | 64x128 | wooden planks with snow |

## Floors: tiles, marble, plaster
| id | size | looks like |
|---|---|---|
| 40 | 64x64 | grey speckled stone |
| 43 | 64x64 | grey granite |
| 44 | 64x64 | grey granite tiles with a diamond |
| 253 | 128x128 | grey marble |
| 266 | 64x64 | white marble |
| 272 | 64x64 | grey plaster |
| 290 | 64x64 | black and white checkerboard |
| 291 | 64x64 | checkerboard with blood |
| 292 | 64x64 | dark checkerboard |
| 293 | 64x64 | cracked grey marble |
| 294 | 64x64 | green and white checkerboard |
| 296 | 128x128 | grey square tiles |
| 297 | 32x32 | grey square tile |
| 299 | 32x32 | grey diamond tile |
| 304, 305, 306 | 32x32 | ornate tile patterns (green, brown, red) |
| 307 | 64x64 | ornate rug-like tile |
| 309 | 64x64 | blue tiles |
| 355 | 64x64 | grey marble |
| 358, 374 | 64x64 | grey granite |
| 363, 365 | 64x64 | grey stone tiles |
| 364 | 64x64 | grey and white ornate pattern |
| 366 | 64x64 | copper-framed tiles |
| 369 | 64x64 | grey plaster |
| 471 | 64x64 | orange and black diamond pattern |
| 473 | 128x128 | dark diamond tiles |
| 474 | 64x64 | dark diamond tile |
| 2448 | 64x64 | light grey marble |
| 2490 | 128x128 | light grey marble |

## Dirt, rock, cave, sand
| id | size | looks like |
|---|---|---|
| 41 | 128x128 | brown cracked rock |
| 42 | 128x128 | brown rock |
| 130, 140 | 128 / 64 | brown rock |
| 160 | 128x128 | brown cave rock |
| 270 | 128x128 | brown dirt / rock |
| 283 | 128x128 | brown rock |
| 300, 301 | 64x64 | brown gravel |
| 404 | 128x128 | brown-grey rock |
| 449 | 128x128 | brown layered rock |
| 512 | 128x128 | brown stone tiles |
| 529 | 64x64 | sand |
| 556 | 128x128 | sandstone blocks |
| 997-1003 | 64x64 | brown earth with weeds (several variants) |
| 2069 | 64x64 | brown pebbles |

## Grass, moss, plants
| id | size | looks like |
|---|---|---|
| 278 | 64x64 | dark green moss / grass |
| 362 | 64x64 | dark green moss |
| 455 | 64x64 | green moss |
| 361 | 128x128 | rock with green and red moss |
| 271 | 64x64 | dark gravel with green |
| 1120-1126 | 64x64 | green grass / leaves (best outdoor grass) |
| 16, 17 | 128x128 | ivy / vines (17 see-through) |
| 18, 2491 | 64x128 | ivy strip |

## Metal, industrial, machines
| id | size | looks like |
|---|---|---|
| 48 | 128x128 | corrugated metal |
| 49 | 128x128 | metal bars / grating |
| 310 | 64x64 | metal frame panel |
| 315 | 64x64 | dark metal panels |
| 438 | 64x64 | metal diamond plate (floor) |
| 439 | 32x32 | metal vent |
| 470 | 64x64 | riveted metal plates |
| 1097 | 64x64 | grey metal pyramid stud |
| 1098 | 64x64 | metal grate |
| 2457 | 64x128 | metal pipes panel |
| 2458 | 128x128 | copper pipes |
| 2460 | 64x128 | ribbed metal pipe |
| 2462, 2463, 2476, 2477 | 64 | machine control panels |
| 854-859 | 64x64 | heart monitor machine |
| 1161-1164 | 32x32 | lever switches |
| 1070-1077 | 32x32 | switches and buttons |

## Flesh, organic, hell
| id | size | looks like |
|---|---|---|
| 230, 232 | 128x128 | brown flesh-rock with veins / chains |
| 236 | 128x128 | flesh wall with a hole |
| 242 | 128x128 | carved spider relief |
| 337 | 128x128 | wall of skulls |
| 1095 | 128x128 | flesh wall with teeth |
| 1116-1119 | 64x64 | dark organic tentacles |
| 2461 | 64x64 | brown skin with holes |
| 2466 | 128x128 | brown organic wall |
| 2459, 2468, 2469, 2471 | 64-128 | organic walls with bumps / eye |

## Liquids, lava, fire (floors and walls)
| id | size | looks like |
|---|---|---|
| 528 | 64x64 | bright orange lava |
| 530-533 | 128x128 | black rock with glowing lava cracks |
| 1029-1036 | 64x64 | dark red-brown wavy rock (lava-like) |
| 2342 | 128x128 | wall of fire |
| 2915-2924 | 64x64 | blue water (animated) |
| 1037-1039 | 128x32 | blue water edge (see-through top) |
| 1005 | 64x64 | blue-white water streaks (waterfall or ice) |
| 1019-1023 | 128x128 | blue whirlpool / portal swirl |
| 1006, 1130 | 64x64 | blood pool |
| 1100-1104 | 64x64 | murky brown water or sludge with a stone edge (not sure) |

## Doors (doorPic)
| id | size | looks like |
|---|---|---|
| 22, 23 | 64x128 | wooden plank door with iron bands |
| 24, 25, 27 | 64x128 | wooden door with a round ornament |
| 28, 29 | 64x128 | plain wooden door |
| 30 | 64x128 | wooden door with a knob |
| 46 | 64x128 | wooden barn door (Z brace) |
| 56, 57 | 64x128 | red door |
| 84 | 64x128 | wooden door |
| 96 | 64x128 | studded iron door |
| 156 | 64x128 | grey metal door |
| 157, 158 | 64x128 | panelled wooden door |
| 176 | 64x128 | wooden door with an iron ring |
| 254 | 64x64 | double wooden doors |
| 325 | 51x50 | metal safe door |
| 389, 392, 393 | 64x128 | wooden doors (393 with an arched window) |
| 645 | 64x128 | wooden door in a metal frame |
| 2451, 2456 | 64x128 | wooden door, snow on top |
| 2452 | 64x128 | ornate carved door |
| 2453 | 64x128 | grey metal column (looks like a shutter) |

Note: 302 (a copper pipe) and 195 (a thin grey strip) are in AI_PROMPT.md's door list, but neither looks like a door.

## Windows, bars, fences
| id | size | looks like |
|---|---|---|
| 58, 59, 104 | 64 | iron bars |
| 155 | 64x64 | prison cell bars |
| 331, 332, 464, 465 | 64x128 | iron bars, see-through |
| 380, 381 | 64x128 | windows |
| 397 | 64x128 | wooden wall with a window |
| 475-478 | 64x128 | gothic windows (green glass) |
| 264 | 128x128 | round stained-glass window |
| 265, 482 | 64-96 | stained-glass figure |
| 1044, 1055, 1056 | 128x128 | iron fence / bars |
| 1064, 1065 | 64x128 | ornate iron gate |

## Decoration (walls)
| id | size | looks like |
|---|---|---|
| 31, 32, 38, 2539 | 64 | bookshelves |
| 2026, 2027 | 128x128 | big bookshelf |
| 63, 64 | 128x128 | wine barrel rack |
| 97, 98, 99 | 64-128 | carved stone panels (98 with a bat) |
| 267, 268, 269 | 64-128 | skull / snake / monster panels |
| 313, 314 | 64x64 | ornate wooden panels |
| 316, 317 | 64x64 | metal skull medallions |
| 483, 484 | 128x128 | ornate wheel panels |
| 643 | 128x128 | spider panel |
| 845-848 | 128x128 | banners (blue, gold, red, green) |
| 610-614, 716-719 | ~64-128 | paintings |
| 1048, 1049 | 32x40 | skull portraits |
| 1066-1069, 1087-1089, 2420-2423 | 128x128 | cobwebs (see-through) |
| 2546, 2547 | 64x64 | wall with a fan |
| 2548-2550 | 64x64 | fans |

## Sky (skyPic): 16 tiles in a row from this number
| id | looks like |
|---|---|
| 2500 | dark grey night clouds |
| 3491 | dark red sky |
| 3678 | brown / dusk sky |

## Everything else
Tiles 512-767, 768-1023 and most of 1024 onward are sprites: enemies, weapons, items, signs,
blood and effects. They're in the full sheets (`TILES0xx.png`) with their numbers, but they're not
made to cover walls or floors.
