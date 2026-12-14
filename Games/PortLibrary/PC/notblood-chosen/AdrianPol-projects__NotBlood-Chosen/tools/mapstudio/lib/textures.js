// Map Studio: Blood's textures by name, and themes (a whole look in one word).
// From tools/tilecatalog/TEXTURES.md: every texture there has a name here. Any tile number works too.
(function (root) {
  'use strict';

  // [name, tile, category, what it looks like]
  const LIST = [
    // stone
    ['stone', 0, 'stone', 'grey stone blocks (castle wall)'], ['stone_rough', 4, 'stone', 'grey stone blocks, rougher'],
    ['stone_dirty', 3, 'stone', 'grey stone blocks with a dirty bottom'], ['stone_panel', 89, 'stone', 'grey stone wall panel'],
    ['cobble_wall', 110, 'stone', 'dark rough cobblestone wall'], ['cobble_strip', 111, 'stone', 'dark cobblestone strip'],
    ['rock_dark', 274, 'stone', 'dark rough rock'], ['gravel_dark', 275, 'stone', 'dark gravel rock'], ['cobbles', 276, 'stone', 'grey cobbles'],
    ['cobbles_round', 277, 'stone', 'dark round cobbles'], ['stones_round', 288, 'stone', 'grey round stones'], ['stone_dark', 289, 'stone', 'dark stone wall'],
    ['stone_mortar', 357, 'stone', 'grey stones with mortar'], ['flagstones_green', 411, 'stone', 'grey-green flagstones'],
    ['stone_moss', 413, 'stone', 'grey stone with green moss'], ['cobbles_orange', 415, 'stone', 'grey cobbles with orange mortar'],
    ['brick_grey_small', 421, 'stone', 'small grey bricks'], ['brick_grey', 424, 'stone', 'grey bricks'], ['stone_blocks', 427, 'stone', 'big grey stone blocks'],
    ['rock_grey', 538, 'stone', 'grey rock wall'], ['cobbles_snow', 2473, 'stone', 'grey cobbles, snow on top'], ['stone_column', 2492, 'stone', 'grey stone column/strip'],
    ['flagstones', 2496, 'stone', 'grey flagstones in light mortar'],
    // brick
    ['brick_panel', 47, 'brick', 'red brick panel in a wooden frame'], ['brick_brown', 90, 'brick', 'brown bricks'], ['brick_brown_big', 91, 'brick', 'brown bricks, big'],
    ['brick_red_dark', 180, 'brick', 'red brick, dark'], ['brick_red', 181, 'brick', 'red brick'], ['brick_red_bright', 182, 'brick', 'bright red brick'],
    ['brick_red2', 383, 'brick', 'red brick'], ['brick_window', 384, 'brick', 'red brick with a lit window'], ['brick_brown2', 385, 'brick', 'brown brick'],
    ['plaster_broken', 414, 'brick', 'broken plaster over brick'], ['brick_snow', 2455, 'brick', 'red brick with snow'],
    // wood
    ['wood_light', 15, 'wood', 'light wood planks (vertical)'], ['wood_panel', 20, 'wood', 'dark wooden wall panels'], ['wood_panel2', 21, 'wood', 'dark wooden wall panels'],
    ['wood_reddish', 34, 'wood', 'dark reddish wood'], ['wood_planks', 67, 'wood', 'wooden planks (horizontal)'], ['wood_braced', 95, 'wood', 'wooden boards with a diagonal brace'],
    ['wood_grid', 105, 'wood', 'wooden panel grid'], ['wood_dark', 170, 'wood', 'dark wooden planks'], ['wood_strips', 177, 'wood', 'dark wood strips'],
    ['wood_boards', 178, 'wood', 'wooden boards'], ['wood_floor_light', 250, 'wood', 'light wooden floor boards'], ['wood_floor', 256, 'wood', 'wooden planks with gaps you see through (for masked walls, not floors)'],
    ['bark', 373, 'wood', 'wood grain / bark'], ['roof_shingles', 377, 'wood', 'wooden roof shingles'], ['wood_plain', 390, 'wood', 'plain brown wood'],
    ['wood_brown', 433, 'wood', 'brown wood'], ['crate', 452, 'wood', 'wooden crate side'], ['crate2', 462, 'wood', 'wooden crate side'], ['crate_grey', 456, 'wood', 'grey crate side'],
    ['wood_dark2', 504, 'wood', 'wooden planks, dark'], ['twigs', 514, 'wood', 'twigs / bark'], ['wood_snow', 2474, 'wood', 'wooden planks with snow'],
    // floors
    ['stone_speckled', 40, 'floor', 'grey speckled stone'], ['granite', 43, 'floor', 'grey granite'], ['granite_diamond', 44, 'floor', 'grey granite tiles with a diamond'],
    ['marble', 253, 'floor', 'grey marble'], ['marble_white', 266, 'floor', 'white marble'], ['plaster', 272, 'floor', 'grey plaster'],
    ['checker', 290, 'floor', 'black and white checkerboard'], ['checker_bloody', 291, 'floor', 'checkerboard with blood'], ['checker_dark', 292, 'floor', 'dark checkerboard'],
    ['marble_cracked', 293, 'floor', 'cracked grey marble'], ['checker_green', 294, 'floor', 'green and white checkerboard'], ['tiles_grey', 296, 'floor', 'grey square tiles'],
    ['tile_small', 297, 'floor', 'grey square tile'], ['tile_diamond', 299, 'floor', 'grey diamond tile'], ['tile_green', 304, 'floor', 'ornate tile pattern, green'],
    ['tile_brown', 305, 'floor', 'ornate tile pattern, brown'], ['tile_red', 306, 'floor', 'ornate tile pattern, red'], ['rug', 307, 'floor', 'ornate rug-like tile'],
    ['tiles_blue', 309, 'floor', 'blue tiles'], ['marble2', 355, 'floor', 'grey marble'], ['granite2', 358, 'floor', 'grey granite'], ['granite3', 374, 'floor', 'grey granite'],
    ['stone_tiles', 363, 'floor', 'grey stone tiles'], ['stone_tiles2', 365, 'floor', 'grey stone tiles'], ['ornate_grey', 364, 'floor', 'grey and white ornate pattern'],
    ['tiles_copper', 366, 'floor', 'copper-framed tiles'], ['plaster2', 369, 'floor', 'grey plaster'], ['diamond_orange', 471, 'floor', 'orange and black diamond pattern'],
    ['diamond_dark', 473, 'floor', 'dark diamond tiles'], ['diamond_dark_small', 474, 'floor', 'dark diamond tile'], ['marble_light', 2448, 'floor', 'light grey marble'],
    ['marble_light_big', 2490, 'floor', 'light grey marble'],
    // dirt and rock
    ['rock_cracked', 41, 'earth', 'brown cracked rock'], ['rock_brown', 42, 'earth', 'brown rock'], ['rock_brown2', 130, 'earth', 'brown rock'], ['rock_brown3', 140, 'earth', 'brown rock'],
    ['cave', 160, 'earth', 'brown cave rock'], ['dirt', 270, 'earth', 'brown dirt / rock'], ['rock_brown4', 283, 'earth', 'brown rock'], ['gravel', 300, 'earth', 'brown gravel'],
    ['gravel2', 301, 'earth', 'brown gravel'], ['rock_brown_grey', 404, 'earth', 'brown-grey rock'], ['rock_layered', 449, 'earth', 'brown layered rock'],
    ['stone_tiles_brown', 512, 'earth', 'brown stone tiles'], ['sand', 529, 'earth', 'sand'], ['sandstone', 556, 'earth', 'sandstone blocks'],
    ['earth_weeds', 997, 'earth', 'brown earth with weeds'], ['earth_weeds2', 998, 'earth', 'brown earth with weeds'], ['earth_weeds3', 999, 'earth', 'brown earth with weeds'],
    ['pebbles', 2069, 'earth', 'brown pebbles'],
    // grass and plants
    ['moss_dark', 278, 'grass', 'dark green moss / grass'], ['moss_dark2', 362, 'grass', 'dark green moss'], ['moss', 455, 'grass', 'green moss'],
    ['rock_moss', 361, 'grass', 'rock with green and red moss'], ['gravel_green', 271, 'grass', 'dark gravel with green'],
    ['grass', 1120, 'grass', 'green grass / leaves (best outdoor grass)'], ['grass2', 1121, 'grass', 'green grass'], ['grass3', 1122, 'grass', 'green grass'],
    ['grass4', 1123, 'grass', 'green grass'], ['grass5', 1124, 'grass', 'green grass'], ['grass6', 1125, 'grass', 'green grass'], ['grass7', 1126, 'grass', 'green grass'],
    ['ivy', 16, 'grass', 'ivy / vines'], ['ivy_seethrough', 17, 'grass', 'ivy / vines, see-through'], ['ivy_strip', 18, 'grass', 'ivy strip'], ['ivy_strip2', 2491, 'grass', 'ivy strip'],
    // metal
    ['metal_corrugated', 48, 'metal', 'corrugated metal'], ['metal_grating', 49, 'metal', 'metal bars / grating'], ['metal_frame', 310, 'metal', 'metal frame panel'],
    ['metal_dark', 315, 'metal', 'dark metal panels'], ['diamond_plate', 438, 'metal', 'metal diamond plate (floor)'], ['vent', 439, 'metal', 'metal vent'],
    ['metal_riveted', 470, 'metal', 'riveted metal plates'], ['metal_studs', 1097, 'metal', 'grey metal pyramid stud'], ['grate', 1098, 'metal', 'metal grate'],
    ['pipes_panel', 2457, 'metal', 'metal pipes panel'], ['pipes_copper', 2458, 'metal', 'copper pipes'], ['pipe_ribbed', 2460, 'metal', 'ribbed metal pipe'],
    ['control_panel', 2462, 'metal', 'machine control panel'], ['control_panel2', 2463, 'metal', 'machine control panel'], ['control_panel3', 2476, 'metal', 'machine control panel'],
    ['control_panel4', 2477, 'metal', 'machine control panel'], ['heart_monitor', 854, 'metal', 'heart monitor machine'],
    // flesh
    ['flesh_rock', 230, 'flesh', 'brown flesh-rock with veins'], ['flesh_chains', 232, 'flesh', 'flesh-rock with chains'], ['flesh_hole', 236, 'flesh', 'flesh wall with a hole'],
    ['spider_relief', 242, 'flesh', 'carved spider relief'], ['skulls', 337, 'flesh', 'wall of skulls'], ['flesh_teeth', 1095, 'flesh', 'flesh wall with teeth'],
    ['tentacles', 1116, 'flesh', 'dark organic tentacles'], ['skin', 2461, 'flesh', 'brown skin with holes'], ['organic', 2466, 'flesh', 'brown organic wall'],
    ['organic_bumps', 2468, 'flesh', 'organic wall with bumps'], ['organic_eye', 2471, 'flesh', 'organic wall with an eye'],
    // liquids
    ['lava', 528, 'liquid', 'bright orange lava'], ['lava_rock', 530, 'liquid', 'black rock with glowing lava cracks'], ['lava_rock2', 531, 'liquid', 'black rock with lava cracks'],
    ['lava_wavy', 1029, 'liquid', 'dark red-brown wavy rock (lava-like)'], ['fire_wall', 2342, 'liquid', 'wall of fire'], ['water', 2915, 'liquid', 'blue water (animated)'],
    ['water_edge', 1037, 'liquid', 'blue water edge (see-through top)'], ['waterfall', 1005, 'liquid', 'blue-white water streaks (waterfall or ice)'],
    ['whirlpool', 1019, 'liquid', 'blue whirlpool / portal swirl'], ['blood', 1006, 'liquid', 'blood pool'], ['blood2', 1130, 'liquid', 'blood pool'],
    ['sludge', 1100, 'liquid', 'murky brown water or sludge with a stone edge'],
    // doors
    ['door_wood_banded', 22, 'door', 'wooden plank door with iron bands'], ['door_wood_banded2', 23, 'door', 'wooden plank door with iron bands'],
    ['door_wood_ornament', 24, 'door', 'wooden door with a round ornament'], ['door_wood_ornament2', 25, 'door', 'wooden door with a round ornament'],
    ['door_wood_ornament3', 27, 'door', 'wooden door with a round ornament'], ['door_wood_plain', 28, 'door', 'plain wooden door'], ['door_wood_plain2', 29, 'door', 'plain wooden door'],
    ['door_wood_knob', 30, 'door', 'wooden door with a knob'], ['door_barn', 46, 'door', 'wooden barn door (Z brace)'], ['door_red', 56, 'door', 'red door'], ['door_red2', 57, 'door', 'red door'],
    ['door_wood', 84, 'door', 'wooden door'], ['door_iron', 96, 'door', 'studded iron door'], ['door_metal', 156, 'door', 'grey metal door'],
    ['door_panelled', 157, 'door', 'panelled wooden door'], ['door_panelled2', 158, 'door', 'panelled wooden door'], ['door_ring', 176, 'door', 'wooden door with an iron ring'],
    ['door_double', 254, 'door', 'double wooden doors'], ['door_safe', 325, 'door', 'metal safe door'], ['door_wood2', 389, 'door', 'wooden door'], ['door_wood3', 392, 'door', 'wooden door'],
    ['door_window', 393, 'door', 'wooden door with an arched window'], ['door_metal_frame', 645, 'door', 'wooden door in a metal frame'], ['door_snow', 2451, 'door', 'wooden door, snow on top'],
    ['door_snow2', 2456, 'door', 'wooden door, snow on top'], ['door_carved', 2452, 'door', 'ornate carved door'], ['shutter', 2453, 'door', 'grey metal column (looks like a shutter)'],
    // windows and bars
    ['bars', 58, 'window', 'iron bars'], ['bars2', 59, 'window', 'iron bars'], ['bars3', 104, 'window', 'iron bars'], ['cell_bars', 155, 'window', 'prison cell bars'],
    ['bars_seethrough', 331, 'window', 'iron bars, see-through'], ['bars_seethrough2', 332, 'window', 'iron bars, see-through'], ['bars_seethrough3', 464, 'window', 'iron bars, see-through'],
    ['bars_seethrough4', 465, 'window', 'iron bars, see-through'], ['window', 380, 'window', 'window'], ['window2', 381, 'window', 'window'], ['window_wood', 397, 'window', 'wooden wall with a window'],
    ['window_gothic', 475, 'window', 'gothic window (green glass)'], ['window_gothic2', 476, 'window', 'gothic window'], ['window_gothic3', 477, 'window', 'gothic window'],
    ['window_gothic4', 478, 'window', 'gothic window'], ['stained_glass_round', 264, 'window', 'round stained-glass window'], ['stained_glass', 265, 'window', 'stained-glass figure'],
    ['stained_glass2', 482, 'window', 'stained-glass figure'], ['fence', 1044, 'window', 'iron fence / bars'], ['fence2', 1055, 'window', 'iron fence'], ['fence3', 1056, 'window', 'iron fence'],
    ['gate_ornate', 1064, 'window', 'ornate iron gate'], ['gate_ornate2', 1065, 'window', 'ornate iron gate'],
    // wall decoration
    ['bookshelf', 31, 'decoration', 'bookshelf'], ['bookshelf2', 32, 'decoration', 'bookshelf'], ['bookshelf3', 38, 'decoration', 'bookshelf'], ['bookshelf4', 2539, 'decoration', 'bookshelf'],
    ['bookshelf_big', 2026, 'decoration', 'big bookshelf'], ['bookshelf_big2', 2027, 'decoration', 'big bookshelf'], ['wine_rack', 63, 'decoration', 'wine barrel rack'],
    ['wine_rack2', 64, 'decoration', 'wine barrel rack'], ['carved_stone', 97, 'decoration', 'carved stone panel'], ['carved_bat', 98, 'decoration', 'carved stone panel with a bat'],
    ['carved_stone2', 99, 'decoration', 'carved stone panel'], ['skull_panel', 267, 'decoration', 'skull panel'], ['snake_panel', 268, 'decoration', 'snake panel'],
    ['monster_panel', 269, 'decoration', 'monster panel'], ['wood_ornate', 313, 'decoration', 'ornate wooden panel'], ['wood_ornate2', 314, 'decoration', 'ornate wooden panel'],
    ['skull_medallion', 316, 'decoration', 'metal skull medallion'], ['skull_medallion2', 317, 'decoration', 'metal skull medallion'], ['wheel_panel', 483, 'decoration', 'ornate wheel panel'],
    ['wheel_panel2', 484, 'decoration', 'ornate wheel panel'], ['spider_panel', 643, 'decoration', 'spider panel'], ['banner_blue', 845, 'decoration', 'blue banner'],
    ['banner_gold', 846, 'decoration', 'gold banner'], ['banner_red', 847, 'decoration', 'red banner'], ['banner_green', 848, 'decoration', 'green banner'],
    ['painting', 610, 'decoration', 'painting'], ['painting2', 611, 'decoration', 'painting'], ['painting3', 612, 'decoration', 'painting'], ['painting4', 613, 'decoration', 'painting'],
    ['painting5', 614, 'decoration', 'painting'], ['painting6', 716, 'decoration', 'painting'], ['skull_portrait', 1048, 'decoration', 'skull portrait'],
    ['cobweb', 1066, 'decoration', 'cobweb (see-through)'], ['cobweb2', 1069, 'decoration', 'cobweb (see-through)'], ['fan_wall', 2546, 'decoration', 'wall with a fan'], ['fan', 2548, 'decoration', 'fan'],
    // sky (16 tiles in a row from this one)
    ['sky_night', 2500, 'sky', 'dark grey night clouds'], ['sky_red', 3491, 'sky', 'dark red sky'], ['sky_dusk', 3678, 'sky', 'brown / dusk sky'],
  ];

  const BY_NAME = new Map(), BY_TILE = new Map();
  for (const [name, tile, cat, desc] of LIST) {
    const e = { name, tile, cat, desc };
    BY_NAME.set(name, e);
    if (!BY_TILE.has(tile)) BY_TILE.set(tile, e);
  }
  // other words people type
  const ALIASES = {
    brick: 'brick_red', bricks: 'brick_red', wood: 'wood_planks', planks: 'wood_planks', wooden_floor: 'wood_floor_light', floorboards: 'wood_floor_light',
    tiles: 'tiles_grey', tile: 'tiles_grey', metal: 'metal_riveted', steel: 'metal_riveted', iron: 'metal_dark', rock: 'rock_grey', earth: 'dirt',
    mud: 'dirt', ground: 'dirt', snow: 'cobbles_snow', concrete: 'plaster', cement: 'plaster', door: 'door_wood_banded', wooden_door: 'door_wood_banded',
    metal_door: 'door_metal', iron_door: 'door_iron', gate: 'gate_ornate', glass: 'window_gothic', stained_glass_window: 'stained_glass', sky: 'sky_night',
    night_sky: 'sky_night', red_sky: 'sky_red', blood_pool: 'blood', castle: 'stone', castle_wall: 'stone', cobblestone: 'cobbles', flagstone: 'flagstones',
    marble_floor: 'marble', carpet: 'rug', books: 'bookshelf', lawn: 'grass', leaves: 'grass', moss_green: 'moss', vines: 'ivy', pipes: 'pipes_copper',
    stone_floor: 'flagstones', stone_wall: 'stone', crate_side: 'crate', roof: 'roof_shingles', shingles: 'roof_shingles', lava_floor: 'lava', fire: 'fire_wall',
  };

  // themes: the textures a room gets unless it says otherwise
  //   outside (the outer walls of a building), wall, floor, ceiling; door (door faces), jamb (the sides of doorways), lift (the sides of lifts and
  //   ledges), trim (window sills, steps), outdoor floor, sky
  const THEMES = {
    castle: { outside: 'stone', wall: 'stone', floor: 'flagstones', ceiling: 'stone_dark', door: 'door_wood_banded', jamb: 'stone_column', lift: 'stone_blocks', trim: 'stone_dark', sky: 'sky_night', ground: 'cobbles' },
    manor: { outside: 'brick_brown', wall: 'wood_panel', floor: 'wood_floor_light', ceiling: 'plaster', door: 'door_panelled', jamb: 'wood_dark', lift: 'wood_dark', trim: 'wood_dark', sky: 'sky_night', ground: 'grass' },
    brick: { outside: 'brick_red', wall: 'brick_red', floor: 'wood_planks', ceiling: 'wood_planks', door: 'door_wood', jamb: 'wood_dark', lift: 'brick_red_dark', trim: 'stone_dark', sky: 'sky_night', ground: 'cobbles' },
    church: { outside: 'stone_blocks', wall: 'stone_blocks', floor: 'marble', ceiling: 'stone_dark', door: 'door_carved', jamb: 'stone_column', lift: 'stone_blocks', trim: 'marble_light', sky: 'sky_night', ground: 'flagstones' },
    crypt: { outside: 'cobble_wall', wall: 'cobble_wall', floor: 'flagstones_green', ceiling: 'rock_dark', door: 'door_iron', jamb: 'cobble_strip', lift: 'stone_dark', trim: 'stone_dark', sky: 'sky_night', ground: 'dirt' },
    cave: { outside: 'rock_brown', wall: 'cave', floor: 'dirt', ceiling: 'rock_brown', door: 'door_barn', jamb: 'rock_layered', lift: 'rock_layered', trim: 'rock_brown', sky: 'sky_dusk', ground: 'dirt' },
    industrial: { outside: 'metal_corrugated', wall: 'metal_riveted', floor: 'diamond_plate', ceiling: 'metal_dark', door: 'door_metal', jamb: 'pipe_ribbed', lift: 'metal_dark', trim: 'metal_frame', sky: 'sky_dusk', ground: 'gravel' },
    hell: { outside: 'flesh_rock', wall: 'flesh_rock', floor: 'organic', ceiling: 'flesh_teeth', door: 'door_red', jamb: 'skulls', lift: 'flesh_chains', trim: 'skulls', sky: 'sky_red', ground: 'lava_rock' },
    garden: { outside: 'stone_moss', wall: 'stone_moss', floor: 'grass', ceiling: 'wood_dark', door: 'gate_ornate', jamb: 'stone_column', lift: 'stone_moss', trim: 'stone_moss', sky: 'sky_night', ground: 'grass' },
    snow: { outside: 'brick_snow', wall: 'brick_snow', floor: 'cobbles_snow', ceiling: 'wood_snow', door: 'door_snow', jamb: 'wood_snow', lift: 'brick_snow', trim: 'cobbles_snow', sky: 'sky_dusk', ground: 'cobbles_snow' },
    warehouse: { outside: 'wood_boards', wall: 'wood_boards', floor: 'wood_planks', ceiling: 'metal_corrugated', door: 'door_barn', jamb: 'wood_dark', lift: 'crate', trim: 'wood_dark', sky: 'sky_dusk', ground: 'gravel' },
    tomb: { outside: 'sandstone', wall: 'sandstone', floor: 'stone_tiles_brown', ceiling: 'sandstone', door: 'door_carved', jamb: 'stone_column', lift: 'sandstone', trim: 'sandstone', sky: 'sky_dusk', ground: 'sand' },
  };
  THEMES.default = THEMES.castle;

  // a texture name, alias or tile number -> tile number (null if unknown)
  function tile(t) {
    if (t == null || t === '') return null;
    if (typeof t === 'number') return t >= 0 && t < 30592 ? Math.floor(t) : null;
    const s = String(t).trim().toLowerCase().replace(/[\s-]+/g, '_');
    if (/^\d+$/.test(s)) return tile(+s);
    if (BY_NAME.has(s)) return BY_NAME.get(s).tile;
    if (ALIASES[s]) return BY_NAME.get(ALIASES[s]).tile;
    if (BY_NAME.has(s.replace(/s$/, ''))) return BY_NAME.get(s.replace(/s$/, '')).tile;
    return null;
  }
  function nameOf(n) { const e = BY_TILE.get(n); return e ? e.name : String(n); }
  function search(q) {
    const words = String(q || '').toLowerCase().split(/[\s,_]+/).filter(Boolean);
    return LIST.filter(([name, t, cat, desc]) => words.every((w) => name.includes(w) || cat.includes(w) || desc.includes(w) || String(t) === w))
      .map(([name, t, cat, desc]) => ({ name, tile: t, cat, desc }));
  }
  function theme(name) {
    if (!name) return THEMES.default;
    return THEMES[String(name).toLowerCase()] || null;
  }

  // tiles with see-through pixels (colour 255): fine on masked walls, bars and fences; on a floor, a ceiling or a
  // solid wall the holes show as magenta in the game (measured from the game's ART files, numbers only)
  const SEETHROUGH = new Set([256, 17, 18, 1098, 1037, 1019, 389, 58, 59, 104, 155, 331, 332, 464, 465, 1044, 1055, 1056, 1064, 1065, 483, 484, 845, 846, 847, 848, 1066, 1069, 2548]);
  const api = { LIST, THEMES, ALIASES, SEETHROUGH, tile, nameOf, search, theme, names: () => LIST.map((e) => e[0]) };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.MSTextures = api;
})(typeof window !== 'undefined' ? window : this);
