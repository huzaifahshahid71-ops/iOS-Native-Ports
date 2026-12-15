// Map Studio: what Blood knows. Player size, commands, channels, keys, sounds, and every thing you can
// place, by plain names. Numbers come from NotBlood's source (source/blood/src) and from measuring the
// game's own maps (status lists, flags and sizes of each kind of sprite as the original levels use them).
(function (root) {
  'use strict';
  const BD = (typeof module !== 'undefined' && module.exports) ? require('../../mapeditor/blooddata.js') : root.BloodData;

  const Z = 16; // z units per Build unit; Map Studio heights are Build units, up is positive

  // Caleb, from the player's sprite (tile 3870 at yrepeat 37) and Blood's ClipMove: radius = clipdist 48 << 2,
  // the eye is 0x1600 above the sprite centre. Steps and jumps were measured in NotBlood itself
  // (tools/calibrate.js): walking he gets up a ledge of 496 but not 504; pressed against a ledge, one jump gets
  // him onto 1440 but not 1472. "step" and "jump" are what to design with so it always works; anything over
  // "unjumpable" can't be climbed at all.
  const PLAYER = {
    radius: 192, height: 1082, eye: 907, crouchHeight: 690,
    stepMax: 496, step: 384, jumpMax: 1440, jump: 1152, unjumpable: 1536,
    minWidth: 448, doorWidth: 512, comfyWidth: 1024, minHeight: 1152, comfyHeight: 2048,
  };

  const COMMANDS = {
    off: 0, on: 1, state: 2, toggle: 3, 'not state': 4, link: 5, lock: 6, unlock: 7, 'toggle lock': 8,
    'stop off': 9, 'stop on': 10, 'stop next': 11, counter: 12, callback: 20, repeat: 21,
    // the things a player or monster can do to an object
    'sprite push': 30, 'sprite impact': 31, 'sprite pickup': 32, 'sprite touch': 33, 'sprite sight': 34, 'sprite proximity': 35, 'sprite explode': 36,
    'sector push': 40, 'sector impact': 41, 'sector enter': 42, 'sector exit': 43, 'wall push': 50, 'wall impact': 51, 'wall touch': 52,
  };
  // words people use for them
  const COMMAND_WORDS = {
    open: 1, close: 0, shut: 0, start: 1, stop: 0, activate: 1, enable: 1, disable: 0, raise: 1, lower: 0, up: 1, down: 0,
    on: 1, off: 0, toggle: 3, flip: 3, switch: 3, lock: 6, unlock: 7, 'toggle lock': 8, spawn: 1, explode: 1, trigger: 1, fire: 1,
    wake: 1, alert: 1, pause: 10, 'stop on': 10, 'stop off': 9, 'stop next': 11, link: 5,
  };
  function command(c) {
    if (typeof c === 'number') return c;
    const s = String(c).trim().toLowerCase().replace(/[_-]+/g, ' ');
    if (/^\d+$/.test(s)) return +s;
    if (s in COMMAND_WORDS) return COMMAND_WORDS[s];
    if (s in COMMANDS) return COMMANDS[s];
    const m = /^(number|value|n)\s*(\d+)$/.exec(s);
    if (m) return 64 + +m[2];
    return null;
  }

  const CHANNELS = {
    'total secrets': 1, 'secret found': 2, 'text': 3, 'exit': 4, 'level exit': 4, 'secret exit': 5, 'custom exit': 6,
    'level start': 7, 'bloodbath start': 8, 'coop start': 9, 'teams start': 10, 'first user channel': 100,
  };
  const FIRST_USER_CHANNEL = 100, LAST_CHANNEL = 1023;

  const KEYS = { skull: 1, eye: 2, fire: 3, dagger: 4, spider: 5, moon: 6, key7: 7 };
  const KEY_ITEM = { 1: 100, 2: 101, 3: 102, 4: 103, 5: 104, 6: 105, 7: 106 };
  function keyNumber(k) {
    if (k == null || k === false || k === 0 || k === '') return 0;
    if (typeof k === 'number') return k >= 1 && k <= 7 ? k : null;
    const s = String(k).toLowerCase().replace(/\s*key$/, '').trim();
    if (/^\d$/.test(s)) return +s >= 1 && +s <= 7 ? +s : null;
    return KEYS[s] || null;
  }

  // a sector that hurts: xsector.damageType is the type + 1 on normal sectors
  const DAMAGE = { fall: 0, burn: 1, fire: 1, lava: 1, bullet: 2, explode: 3, explosion: 3, drown: 4, choke: 4, spirit: 5, tesla: 6, shock: 6 };

  // sector sound sprite (type 709) presets: start opening, done opening, start closing, done closing
  const SOUNDS = {
    stone: [106, 157, 106, 157], 'stone door': [106, 160, 106, 160], wood: [101, 0, 100, 160], 'wood door': [101, 0, 100, 160],
    creak: [117, 0, 117, 156], metal: [110, 150, 110, 150], lift: [105, 153, 105, 153], elevator: [105, 153, 105, 153],
    platform: [113, 164, 113, 164], hydraulic: [111, 159, 111, 159], slide: [120, 168, 121, 169], air: [107, 0, 107, 0], none: [0, 0, 0, 0],
  };

  // ---- things ---------------------------------------------------------------------------------------
  // stat: status list; cstat: sprite flags as the original maps use them; x: needs an x-sprite.
  // tile/xr/yr: picture and size; face: how it stands (face, wall, floor).
  const THINGS = [];
  const BY_NAME = new Map();
  function add(names, type, o) {
    const info = (BD && BD.sprite && BD.sprite[type]) || {};
    const t = Object.assign({
      type, name: names[0], names, group: info.group || 'Other', caption: info.name || names[0],
      tile: info.tile != null ? info.tile : 0, xr: info.xr || 64, yr: info.yr || info.xr || 64, pal: info.pal || 0,
      stat: 0, cstat: 128, x: true, dataNames: info.data || null,
    }, o);
    THINGS.push(t);
    for (const n of names) BY_NAME.set(norm(n), t);
    return t;
  }
  function norm(s) { return String(s).toLowerCase().replace(/['’]/g, '').replace(/[^a-z0-9]+/g, ' ').trim(); }

  // player starts
  add(['player start', 'start', 'single player start', 'coop start'], 1, { group: 'Start', stat: 0, cstat: 128, tile: 2522, xr: 64, yr: 64, start: 'single' });
  add(['bloodbath start', 'deathmatch start', 'dm start', 'mp start', 'multiplayer start'], 2, { group: 'Start', stat: 0, cstat: 128, tile: 2522, xr: 64, yr: 64, start: 'bloodbath' });

  // weapons (status list 3: items)
  const W = (n, t) => add(n, t, { group: 'Weapon', stat: 3, cstat: 128, item: true });
  W(['random weapon'], 40); W(['sawed off', 'sawed-off', 'shotgun', 'sawedoff'], 41); W(['tommy gun', 'tommygun', 'machine gun', 'tommy'], 42);
  W(['flare gun', 'flare pistol', 'flaregun'], 43); W(['voodoo doll', 'voodoo'], 44); W(['tesla cannon', 'tesla'], 45);
  W(['napalm launcher', 'napalm'], 46); W(['pitchfork'], 47); W(['spray can', 'aerosol', 'flamethrower'], 48);
  W(['dynamite', 'tnt'], 49); W(['life leech', 'leech'], 50);
  // ammo
  const A = (n, t, cs) => add(n, t, { group: 'Ammo', stat: 3, cstat: cs || 128, item: true });
  A(['spray can ammo', 'aerosol ammo'], 60, 384); A(['tnt bundle', 'bundle of tnt'], 62, 384); A(['tnt case', 'case of tnt', 'tnt box'], 63, 384);
  A(['proximity bomb', 'proximity detonator', 'prox bomb'], 64); A(['remote bomb', 'remote detonator'], 65); A(['trapped soul', 'soul'], 66);
  A(['shells', '4 shells', 'shotgun shells'], 67); A(['box of shells', 'shell box', 'shells box'], 68); A(['bullets', 'few bullets'], 69);
  A(['voodoo ammo'], 70); A(['bullet drum', 'drum of bullets', 'drum'], 72); A(['tesla charge', 'tesla ammo'], 73); A(['flares', 'flare ammo'], 76);
  A(['gasoline', 'gas can', 'napalm ammo', 'gasoline can'], 79);
  // keys, health, power-ups, armour
  const I = (n, t, g, o) => add(n, t, Object.assign({ group: g || 'Item', stat: 3, cstat: 128, item: true }, o));
  I(['skull key'], 100, 'Key'); I(['eye key'], 101, 'Key'); I(['fire key'], 102, 'Key'); I(['dagger key'], 103, 'Key');
  I(['spider key'], 104, 'Key'); I(['moon key'], 105, 'Key'); I(['key 7', 'key7'], 106, 'Key');
  I(['doctors bag', 'doctor bag', 'medkit'], 107, 'Health'); I(['medicine pouch', 'pouch'], 108, 'Health'); I(['life essence', 'essence', 'health'], 109, 'Health');
  I(['life seed', 'seed'], 110, 'Health'); I(['red potion', 'potion'], 111, 'Health');
  I(['feather fall'], 112, 'Power-up'); I(['shadow cloak', 'invisibility', 'cloak'], 113, 'Power-up'); I(['death mask', 'invulnerability'], 114, 'Power-up');
  I(['jump boots', 'boots of jumping', 'boots'], 115, 'Power-up'); I(['guns akimbo', 'akimbo', 'two guns'], 117, 'Power-up'); I(['diving suit'], 118, 'Power-up');
  I(['gas mask'], 119, 'Power-up'); I(['crystal ball'], 121, 'Power-up'); I(['reflective shots', 'reflect shots'], 124, 'Power-up');
  I(['beast vision'], 125, 'Power-up'); I(['delirium shroom', 'shroom'], 128, 'Power-up'); I(['tome'], 136, 'Item');
  I(['asbestos armor', 'asbestos armour'], 139, 'Armor'); I(['basic armor', 'armor', 'armour', 'basic armour'], 140, 'Armor');
  I(['body armor', 'body armour'], 141, 'Armor'); I(['fire armor', 'fire armour'], 142, 'Armor'); I(['spirit armor', 'spirit armour'], 143, 'Armor');
  I(['super armor', 'super armour'], 144, 'Armor');
  add(['blue flag', 'blue team base'], 145, { group: 'Item', stat: 3, cstat: 384 }); add(['red flag', 'red team base'], 146, { group: 'Item', stat: 3, cstat: 384 });

  // monsters (status list 6)
  const D = (n, t, o) => add(n, t, Object.assign({ group: 'Monster', stat: 6, cstat: 384, dude: true }, o));
  D(['tommy cultist', 'cultist tommy', 'cultist', 'fanatic'], 201); D(['shotgun cultist', 'cultist shotgun', 'acolyte'], 202);
  D(['axe zombie', 'zombie'], 203); D(['butcher', 'bloated butcher', 'fat zombie'], 204); D(['earth zombie', 'buried zombie', 'ground zombie'], 205);
  D(['gargoyle', 'flesh gargoyle'], 206); D(['stone gargoyle'], 207); D(['flesh statue', 'gargoyle statue'], 208); D(['stone statue'], 209);
  D(['phantasm', 'ghost'], 210); D(['hell hound', 'hound', 'hellhound'], 211); D(['hand', 'creepy hand'], 212);
  D(['brown spider', 'spider'], 213); D(['red spider'], 214); D(['black spider'], 215); D(['mother spider'], 216);
  D(['gill beast', 'gillbeast'], 217); D(['bone eel', 'eel'], 218); D(['bat'], 219); D(['rat'], 220);
  D(['green pod', 'pod'], 221); D(['green tentacle', 'tentacle'], 222); D(['fire pod'], 223); D(['fire tentacle'], 224);
  D(['cerberus'], 227); D(['cerberus one head', 'one headed cerberus'], 228); D(['tchernobog', 'boss'], 229);
  D(['prone tommy cultist', 'prone cultist'], 230); D(['sleeping zombie', 'lying zombie', 'sleep zombie'], 244); D(['innocent', 'civilian'], 245);
  D(['prone shotgun cultist'], 246); D(['tesla cultist'], 247); D(['tnt cultist', 'dynamite cultist'], 248); D(['beast cultist'], 249);
  D(['tiny caleb'], 250); D(['beast'], 251);
  D(['burning innocent'], 239, { group: 'Monster' }); D(['burning cultist'], 240); D(['burning zombie', 'burning axe zombie'], 241); D(['burning butcher'], 242);

  // hazards and things (status list 4), traps (11)
  add(['tnt barrel', 'explosive barrel', 'barrel'], 400, { group: 'Hazard', stat: 4, cstat: 385, tile: 907 });
  add(['armed proximity bomb'], 401, { group: 'Hazard', stat: 4, cstat: 33153 });
  add(['armed remote bomb'], 402, { group: 'Hazard', stat: 4, cstat: 385 });
  add(['crate face', 'breakable crate face'], 405, { group: 'Thing', stat: 4, cstat: 385 });
  add(['glass window', 'breakable glass'], 406, { group: 'Thing', stat: 4, cstat: 16 + 64 + 1 });
  add(['fluorescent light', 'light tube'], 407, { group: 'Thing', stat: 4, cstat: 417 });
  add(['wall crack', 'crack'], 408, { group: 'Thing', stat: 4, cstat: 208 });
  add(['spider web', 'web'], 410, { group: 'Thing', stat: 4, cstat: 407 });
  add(['metal grate', 'grate sprite'], 411, { group: 'Thing', stat: 4, cstat: 401 });
  add(['burning tree', 'flammable tree'], 412, { group: 'Thing', stat: 4, cstat: 385 });
  add(['machine gun trap', 'mg trap', 'turret'], 413, { group: 'Trap', stat: 4, cstat: 209 });
  add(['falling rock'], 414, { group: 'Thing', stat: 4, cstat: 385 });
  add(['pail', 'kickable pail'], 415, { group: 'Thing', stat: 4, cstat: 385 });
  add(['gib object', 'breakable object'], 416, { group: 'Thing', stat: 4, cstat: 385 });
  add(['explode object', 'exploding object'], 417, { group: 'Thing', stat: 4, cstat: 385 });
  add(['zombie head'], 427, { group: 'Thing', stat: 4, cstat: 385 });
  add(['flame trap', 'flamer'], 452, { group: 'Trap', stat: 11, cstat: 208 });
  add(['saw blade', 'circular saw', 'saw'], 454, { group: 'Trap', stat: 11, cstat: 8337 });
  add(['zap trap', 'electric trap', 'switched zap'], 456, { group: 'Trap', stat: 11, cstat: 144 });
  add(['pendulum'], 457, { group: 'Trap', stat: 11, cstat: 144 });
  add(['guillotine'], 458, { group: 'Trap', stat: 11, cstat: 8337 });
  add(['hidden exploder', 'exploder', 'explosion'], 459, { group: 'Trap', stat: 11, cstat: 32768 + 128, tile: 908, xr: 4, yr: 64 });

  // switches (status list 0; the picture shows tile + state)
  add(['switch', 'toggle switch', 'button', 'lever'], 20, { group: 'Switch', stat: 0, cstat: 464, tile: 1070, xr: 40, yr: 40, switch: true });
  add(['one way switch', '1 way switch', 'oneway switch'], 21, { group: 'Switch', stat: 0, cstat: 464, tile: 1070, xr: 40, yr: 40, switch: true });
  add(['combination switch', 'combo switch', 'dial'], 22, { group: 'Switch', stat: 0, cstat: 464, tile: 1161, xr: 40, yr: 40, switch: true });
  add(['padlock'], 23, { group: 'Switch', stat: 0, cstat: 464, tile: 948, xr: 64, yr: 64 });

  // markers and generators: invisible in the game
  add(['off marker'], 3, { group: 'Marker', stat: 10, cstat: 32896, x: false, tile: 2319 });
  add(['on marker'], 4, { group: 'Marker', stat: 10, cstat: 32896, x: false, tile: 2319 });
  add(['axis marker', 'axis'], 5, { group: 'Marker', stat: 10, cstat: 32896, x: false, tile: 2319 });
  add(['lower link'], 6, { group: 'Marker', stat: 0, cstat: 128 }); add(['upper link'], 7, { group: 'Marker', stat: 0, cstat: 128 });
  add(['teleport target', 'warp destination', 'teleport destination'], 8, { group: 'Marker', stat: 10, cstat: 32896, x: false, tile: 2319 });
  add(['upper water'], 9, { group: 'Marker', stat: 0, cstat: 128 }); add(['lower water'], 10, { group: 'Marker', stat: 0, cstat: 128 });
  add(['upper stack'], 11, { group: 'Marker', stat: 0, cstat: 128 }); add(['lower stack'], 12, { group: 'Marker', stat: 0, cstat: 128 });
  add(['upper goo'], 13, { group: 'Marker', stat: 0, cstat: 128 }); add(['lower goo'], 14, { group: 'Marker', stat: 0, cstat: 128 });
  add(['path marker'], 15, { group: 'Marker', stat: 16, cstat: 32896 });
  add(['monster spawner', 'dude spawn', 'spawner', 'enemy spawner'], 18, { group: 'Marker', stat: 0, cstat: 32896 });
  add(['earthquake', 'quake'], 19, { group: 'Marker', stat: 0, cstat: 32896 });
  add(['trigger generator', 'timer', 'repeater'], 700, { group: 'Generator', stat: 0, cstat: 32896 });
  add(['water drip', 'drip'], 701, { group: 'Generator', stat: 0, cstat: 32896 + 32 });
  add(['blood drip'], 702, { group: 'Generator', stat: 0, cstat: 32896 });
  add(['fireball generator', 'fireball trap'], 703, { group: 'Trap', stat: 0, cstat: 32896 + 80 });
  add(['ecto skull generator'], 704, { group: 'Trap', stat: 0, cstat: 32896 + 80 });
  add(['dart trap', 'dart generator'], 705, { group: 'Trap', stat: 0, cstat: 32896 + 80 });
  add(['bubbles', 'bubble generator'], 706, { group: 'Generator', stat: 0, cstat: 32896 });
  add(['many bubbles'], 707, { group: 'Generator', stat: 0, cstat: 32896 });
  add(['sound', 'sound effect', 'sfx'], 708, { group: 'Sound', stat: 0, cstat: 32896 });
  add(['sector sound', 'door sound'], 709, { group: 'Sound', stat: 0, cstat: 32896 });
  add(['ambient sound', 'ambience', 'ambient'], 710, { group: 'Sound', stat: 12, cstat: 32896 });
  add(['player sound', 'music cue'], 711, { group: 'Sound', stat: 0, cstat: 32896 });

  // lights and plain decorations (status list 0, no x-sprite)
  add(['torch', 'wall torch'], 30, { group: 'Light', stat: 0, cstat: 384, x: false, tile: 560, xr: 64, yr: 64 });
  add(['candle'], 32, { group: 'Light', stat: 0, cstat: 384, x: false, tile: 938, xr: 64, yr: 64 });

  // Decorations: plain sprites (type 0) by picture. face: 'face' (always faces you), 'wall' (flat on a wall),
  // 'floor' (lying flat). block: players bump into it. Tile numbers picked from the game's art.
  const DECOR = {
    'pine tree': [541, 'face', 1], 'pine tree 2': [544, 'face', 1], 'dead tree': [543, 'face', 1], 'bare tree': [540, 'face', 1],
    'bare tree 2': [542, 'face', 1], 'thin tree': [545, 'face', 1], 'cypress': [547, 'face', 1], 'grass tuft': [546, 'face', 0], 'bush': [926, 'face', 0],
    'potted plant': [1009, 'face', 1], 'plant vase': [1013, 'face', 1], 'dried bush': [608, 'face', 0],
    'stone post': [534, 'face', 1], 'dark post': [535, 'face', 1], 'angel statue': [536, 'face', 1], 'vase': [537, 'face', 1], 'urn': [642, 'face', 1],
    'urn on pedestal': [707, 'face', 1], 'tall vase': [739, 'face', 1], 'gargoyle statue': [572, 'face', 1], 'statue in niche': [576, 'wall', 0],
    'knight armor': [715, 'face', 1], 'wooden barrel': [925, 'face', 1], 'oil drum': [563, 'face', 1], 'wooden post': [916, 'face', 1],
    'candlestick': [561, 'face', 0], 'candelabra': [564, 'face', 1], 'candles': [584, 'face', 0], 'skull candle': [601, 'face', 0],
    'chandelier': [628, 'face', 0], 'hanging lamp': [944, 'face', 0], 'lantern': [693, 'face', 0], 'fire': [908, 'face', 0], 'big fire': [731, 'face', 0],
    'white glow': [624, 'face', 0], 'orange glow': [626, 'face', 0], 'smoke': [672, 'face', 0],
    'headstone': [701, 'face', 1], 'headstone 2': [702, 'face', 1], 'headstone 3': [704, 'face', 1], 'headstone 4': [706, 'face', 1],
    'grave cross': [703, 'face', 1], 'wooden cross': [678, 'face', 1], 'tombstone': [1159, 'face', 1],
    'skull': [683, 'face', 0], 'skull pile': [684, 'face', 0], 'corpse': [680, 'floor', 0], 'body parts': [682, 'face', 0], 'crucified man': [648, 'face', 1],
    'hanging body': [631, 'face', 0], 'clock': [720, 'face', 1], 'chair': [758, 'face', 1], 'small table': [649, 'face', 1], 'bottle': [759, 'face', 0],
    'pot': [604, 'face', 0], 'cage': [1044, 'face', 1], 'chains': [948, 'wall', 0], 'cobweb': [1069, 'wall', 0], 'cobweb corner': [1087, 'wall', 0],
    'painting': [610, 'wall', 0], 'painting 2': [611, 'wall', 0], 'painting 3': [613, 'wall', 0], 'portrait': [617, 'wall', 0], 'madonna painting': [716, 'wall', 0],
    'mirror': [710, 'wall', 0], 'shield': [578, 'wall', 0], 'gargoyle face': [622, 'wall', 0], 'bull skull': [634, 'wall', 0], 'wreath': [633, 'wall', 0],
    'exit sign': [761, 'wall', 0], 'danger sign': [933, 'wall', 0], 'scythe': [1080, 'wall', 0], 'boarded planks': [1142, 'wall', 0], 'fountain spray': [1014, 'face', 0],
    'weapon rack': [714, 'wall', 0], 'round window': [676, 'wall', 0],
  };
  // How big each one is and how it stands, as Blood's own maps place it: the median repeat over the 55 levels in
  // BLOOD.RFF and the 22 test maps in notblood.pk3 (numbers only), and how most of them stand (face, wall, floor).
  // The few never placed as sprites there have sizes chosen to stand at a believable height next to Caleb.
  const DECOR_SIZE = { 534: [64, 48, 'face'], 535: [64, 48, 'face'], 536: [144, 144, 'face'], 537: [40, 40, 'face'], 540: [64, 64, 'face'], 541: [120, 128, 'face'], 542: [64, 64, 'face'], 543: [64, 64, 'face'], 544: [72, 72, 'face'], 545: [64, 64, 'face'], 546: [32, 104, 'face'], 547: [64, 64, 'face'], 561: [88, 88, 'face'], 563: [56, 48, 'face'], 564: [64, 64, 'face'], 572: [56, 48, 'face'], 576: [64, 64, 'wall'], 578: [64, 64, 'wall'], 584: [48, 48, 'face'], 601: [32, 32, 'face'], 604: [64, 64, 'face'], 608: [56, 64, 'face'], 610: [42, 42, 'wall'], 611: [56, 56, 'wall'], 613: [48, 40, 'wall'], 617: [56, 56, 'wall'], 622: [72, 72, 'wall'], 624: [8, 8, 'face'], 626: [88, 24, 'wall'], 628: [64, 64, 'face'], 631: [56, 56, 'face'], 633: [64, 64, 'wall'], 634: [56, 56, 'wall'], 642: [40, 40, 'face'], 648: [96, 96, 'face'], 649: [32, 48, 'face'], 672: [48, 64, 'face'], 676: [40, 40, 'wall'], 678: [32, 32, 'face'], 680: [40, 40, 'face'], 682: [32, 32, 'face'], 683: [48, 48, 'face'], 684: [64, 64, 'face'], 693: [48, 48, 'face'], 701: [64, 64, 'face'], 702: [40, 40, 'face'], 703: [64, 64, 'face'], 704: [64, 64, 'face'], 706: [64, 64, 'face'], 707: [56, 56, 'face'], 710: [48, 48, 'wall'], 714: [64, 64, 'wall'], 715: [112, 112, 'face'], 716: [35, 36, 'wall'], 720: [56, 56, 'face'], 731: [56, 64, 'floor'], 739: [48, 48, 'face'], 758: [40, 40, 'face'], 759: [48, 40, 'face'], 761: [64, 64, 'wall'], 908: [64, 64, 'face'], 916: [64, 64, 'face'], 925: [64, 64, 'face'], 926: [64, 64, 'floor'], 933: [40, 40, 'wall'], 944: [56, 56, 'face'], 948: [48, 48, 'wall'], 1009: [64, 64, 'face'], 1013: [64, 64, 'face'], 1014: [96, 96, 'face'], 1044: [50, 64, 'wall'], 1069: [32, 32, 'wall'], 1080: [24, 24, 'wall'], 1087: [32, 32, 'wall'], 1142: [32, 32, 'wall'], 1159: [40, 40, 'face'] };
  // standing ones are centred (cstat 128) as in Blood's maps: the compiler lifts them by half their height so
  // their bottom is on the floor (without the flag, pictures whose origin is at their foot floated)
  // drawn by the game as 3D voxel models (picanm view type 6, 7 spins): they turn with the sprite's angle
  const VOXEL = new Set([925, 701, 704, 706, 703, 678, 1159, 758, 1142, 916]);
  for (const n of Object.keys(DECOR)) {
    const [tile, face0, block] = DECOR[n];
    const [xr, yr, face] = DECOR_SIZE[tile] || [64, 64, face0];
    add([n], 0, { group: 'Decoration', stat: 0, cstat: (face === 'wall' ? 16 + 64 : face === 'floor' ? 32 : 128) | (block && face === 'face' ? 1 : 0), x: false, tile, xr, yr, decor: true, face, voxel: VOXEL.has(tile) });
  }

  // switch pictures: the off picture; the on picture is the next tile
  const SWITCH_LOOKS = {
    knob: 1070, 'two buttons': 1072, lever: 1074, 'lever box': 1076, 'light switch': 1078, button: 1046, 'red button': 1046, 'skull portrait': 1048,
    'horned plaque': 318, 'pull chain': 468, dial: 1161,
  };

  function thing(name) {
    if (name == null) return null;
    if (typeof name === 'number') return THINGS.find((t) => t.type === name && !t.decor) || null;
    const k = norm(name);
    if (BY_NAME.has(k)) return BY_NAME.get(k);
    if (/^\d+$/.test(k)) return thing(+k);
    if (BY_NAME.has(k.replace(/s$/, ''))) return BY_NAME.get(k.replace(/s$/, ''));
    return null;
  }
  // closest names, for "did you mean"
  function suggest(name, list, n) {
    const k = norm(name);
    const names = list || [...BY_NAME.keys()];
    const score = (a) => { if (a.includes(k) || k.includes(a)) return 0; return lev(a, k); };
    return names.map((a) => [a, score(a)]).sort((p, q) => p[1] - q[1]).slice(0, n || 4).map((p) => p[0]);
  }
  function lev(a, b) {
    const d = Array.from({ length: a.length + 1 }, (_, i) => [i]);
    for (let j = 1; j <= b.length; j++) d[0][j] = j;
    for (let i = 1; i <= a.length; i++) for (let j = 1; j <= b.length; j++) d[i][j] = Math.min(d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + (a[i - 1] === b[j - 1] ? 0 : 1));
    return d[a.length][b.length];
  }

  const api = {
    Z, PLAYER, COMMANDS, COMMAND_WORDS, command, CHANNELS, FIRST_USER_CHANNEL, LAST_CHANNEL, KEYS, KEY_ITEM, keyNumber, DAMAGE, SOUNDS,
    THINGS, thing, suggest, norm, SWITCH_LOOKS, DECOR,
  };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.MSBlood = api;
})(typeof window !== 'undefined' ? window : this);
