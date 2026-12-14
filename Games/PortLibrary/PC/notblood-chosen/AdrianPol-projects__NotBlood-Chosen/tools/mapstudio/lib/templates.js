// Map Studio templates: ready-made rooms, buildings, outdoor areas and gameplay pieces. Put them in a map
// script's "use" list; each one adds rooms, doors, things, switches and links, and can be combined freely.
//
//   {"use": [{"template": "tower", "id": "t1", "in": "yard", "place": "ne", "height": 3072},
//            {"template": "house", "id": "h1", "at": [2048, 4096], "facing": "east", "outside": "yard"}]}
//
// Every template is built facing south (its door or front on the south side); "facing" turns it.
// Its parts get ids "<id>.<part>" (like "t1.top" or "h1.door"); the main room has the template's own id,
// so doors and links can use it like any room. msmap templates lists them all with their options.
(function (root) {
  'use strict';
  const DEFS = new Map();
  const ALIAS = new Map();
  const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
  const lower = (s) => String(s == null ? '' : s).trim().toLowerCase();
  const isPoint = (p) => Array.isArray(p) && p.length >= 2 && isFinite(p[0]) && isFinite(p[1]);

  // ---- turning: k quarter turns clockwise (as seen on the map, north up) -----------------------------
  const CW = { north: 'east', east: 'south', south: 'west', west: 'north', ne: 'se', se: 'sw', sw: 'nw', nw: 'ne',
    n: 'e', e: 's', s: 'w', w: 'n', northeast: 'southeast', southeast: 'southwest', southwest: 'northwest', northwest: 'northeast' };
  const FACING_TURNS = { south: 0, s: 0, west: 1, w: 1, north: 2, n: 2, east: 3, e: 3 };
  function turnDir(d, k) {
    if (typeof d !== 'string') return d;
    let s = lower(d);
    if (!(s in CW)) return d;
    for (let i = 0; i < k; i++) s = CW[s];
    return s;
  }

  // a builder in the template's own space: (0,0) is its north-west corner, size [W, H] before turning
  function Builder(id, p, ctx, W, H) {
    const k = ((FACING_TURNS[lower(p.facing || p.front || 'south')] ?? (Math.round((+p.rotate || 0) / 90))) % 4 + 4) % 4;
    const [ax, ay] = ctx.anchor;
    const out = { rooms: [], connections: [], things: [], switches: [], links: [], size: k % 2 ? [H, W] : [W, H] };
    const pt = (x, y) => {
      let X = x, Y = y, w = W, h = H;
      for (let i = 0; i < k; i++) { const nx = h - Y, ny = X; X = nx; Y = ny; const t = w; w = h; h = t; }
      return [Math.round(ax + X), Math.round(ay + Y)];
    };
    const rect = (x1, y1, x2, y2) => { const a = pt(x1, y1), b = pt(x2, y2); return [Math.min(a[0], b[0]), Math.min(a[1], b[1]), Math.max(a[0], b[0]), Math.max(a[1], b[1])]; };
    const ID = (part) => (part === '' || part == null ? id : `${id}.${part}`);
    const D = (d) => turnDir(d, k);
    const fixRoom = (r) => {
      const o = Object.assign({}, r);
      o.id = ID(r.id);
      if (r.rect) o.rect = rect(...r.rect);
      if (r.rects) o.rects = r.rects.map((q) => rect(...q));
      if (r.poly) o.poly = r.poly.map((q) => pt(q[0], q[1]));
      if (r.circle) o.circle = Object.assign({}, r.circle, { center: pt(r.circle.center[0], r.circle.center[1]) });
      if (r.in !== undefined) o.in = r.in === '' ? id : r.inOuter ? r.in : ID(r.in);
      delete o.inOuter;
      if (r.slope) {
        const one = (sl) => (sl ? Object.assign({}, sl, { dir: D(sl.dir) }) : sl);
        o.slope = sl2(r.slope, one);
      }
      if (r.stairs) o.stairs = Object.assign({}, r.stairs, { dir: D(r.stairs.dir) });
      if (r.teleport && typeof r.teleport === 'object') o.teleport = Object.assign({}, r.teleport, r.teleport.to !== undefined && !r.teleport.outer ? { to: ID(r.teleport.to) } : {}, r.teleport.facing ? { facing: D(r.teleport.facing) } : {});
      for (const t of ['things', 'switches']) if (r[t]) delete o[t];
      return o;
    };
    function sl2(s, one) { return s.floor || s.ceiling ? { floor: one(s.floor), ceiling: one(s.ceiling) } : one(s); }
    const B = {
      W, H, k, p, ctx, id, ID, D, pt, rect,
      // rooms: ids are local ("hall"), "" is the template's own main room
      room(r) { out.rooms.push(fixRoom(r)); return ID(r.id); },
      // a door, opening or window: "between" uses local ids; outer room ids go in "outer"
      conn(c) {
        const o = Object.assign({}, c);
        o.between = c.between.map((x) => (typeof x === 'object' && x && x.outer !== undefined ? String(x.outer) : ID(x)));
        if (c.id !== undefined) o.id = ID(c.id);
        if (c.at) o.at = pt(c.at[0], c.at[1]);
        if (c.side) o.side = D(c.side);
        delete o.outer;
        out.connections.push(o);
        return o.id;
      },
      thing(t) {
        const o = Object.assign({}, t);
        if (t.id !== undefined) o.id = ID(t.id);
        if (t.room !== undefined) o.room = t.outer ? t.room : ID(t.room);
        if (t.at) o.at = pt(t.at[0], t.at[1]);
        for (const f of ['spot', 'facing', 'wall']) if (t[f]) o[f] = D(t[f]);
        if (t.offset) { const a = pt(0, 0), b = pt(t.offset[0], t.offset[1]); o.offset = [b[0] - a[0], b[1] - a[1]]; }
        delete o.outer;
        out.things.push(o);
      },
      switch(t) {
        const o = Object.assign({}, t);
        if (t.id !== undefined) o.id = ID(t.id);
        if (t.room !== undefined) o.room = ID(t.room);
        if (t.at) o.at = pt(t.at[0], t.at[1]);
        for (const f of ['spot', 'wall']) if (t[f]) o[f] = D(t[f]);
        if (t.opens !== undefined) o.opens = [].concat(t.opens).map((x) => (typeof x === 'object' ? x.outer : ID(x)));
        out.switches.push(o);
      },
      link(l) { out.links.push(l); },
      note(s) { out.note = out.note ? out.note + ' ' + s : s; },
      out,
    };
    return B;
  }

  // ---- reading options ---------------------------------------------------------------------------------------
  function opt(p, name, def, min, max) {
    let v = p[name];
    if (v === undefined || v === null || v === '') return def;
    if (typeof def === 'number') {
      v = +v;
      if (!isFinite(v)) throw Object.assign(new Error(`"${name}" should be a number`), { hint: `like "${name}": ${def}` });
      if (min !== undefined) v = Math.max(min, v);
      if (max !== undefined) v = Math.min(max, v);
      return Math.round(v);
    }
    if (typeof def === 'boolean') return !!v;
    return v;
  }
  function sizeOpt(p, def) {
    const s = p.size;
    if (s === undefined) return def;
    if (isFinite(s)) return [Math.round(+s), Math.round(+s)];
    if (isPoint(s)) return [Math.round(+s[0]), Math.round(+s[1])];
    throw Object.assign(new Error('"size" should be [width, depth]'), { hint: `like "size": [${def[0]}, ${def[1]}]` });
  }
  // the room outside a building, for its door: "outside" or the room it is "in"
  const outsideOf = (p) => (p.outside !== undefined ? String(p.outside) : p.in !== undefined ? String(p.in) : null);
  // a seeded random number generator, so the same seed gives the same map
  function rng(seed) {
    // mulberry32 on a hashed seed: small seeds give well-spread numbers from the first draw
    let s = [...String(seed == null ? 1 : seed)].reduce((a, c) => Math.imul(a ^ c.charCodeAt(0), 2654435761) >>> 0, 0x9e3779b9);
    return () => {
      s = (s + 0x6d2b79f5) >>> 0;
      let t = s;
      t = Math.imul(t ^ (t >>> 15), t | 1);
      t ^= t + Math.imul(t ^ (t >>> 7), t | 61);
      return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
    };
  }

  // def: {name, aliases, group, desc, options: {name: [default, what it does]}, size(p) -> [w, h] facing south, build(B, p)}
  function def(d) {
    DEFS.set(d.name, d);
    for (const a of d.aliases || []) ALIAS.set(a, d.name);
  }

  // ======================================== buildings ============================================
  def({
    name: 'house', aliases: ['hut', 'cottage', 'shack', 'cabin'], group: 'Building',
    desc: 'A small house with walls, a roof, a door at the front and windows: somewhere to hide and jump out from.',
    options: { size: [[2560, 2048], 'outside size [width, depth]'], height: [1792, 'inside height'], outside: [null, 'the room the door opens to (default: the room it is "in")'],
      windows: [true, 'windows on the sides'], door: ['door', '"door", "opening" or "none"'], theme: [null, 'look (manor, brick, castle, ...)'], loot: [null, 'a thing to put inside, like "shotgun"'], light: [8, 'shade inside (higher is darker)'] },
    size: (p) => sizeOpt(p, [2560, 2048]),
    build(B, p) {
      const t = 128, h = opt(p, 'height', 1792, 1280, 8192), out = outsideOf(p);
      B.room({ id: '', rect: [t, t, B.W - t, B.H - t], walls: t, height: h, theme: p.theme || 'manor', light: opt(p, 'light', 8, -128, 127) });
      if (!out) { B.note('no "outside" or "in": the house has no door'); return; }
      const door = lower(p.door || 'door');
      if (door !== 'none') B.conn({ id: 'door', type: door === 'opening' ? 'opening' : 'door', between: [{ outer: out }, ''], side: 'south', width: Math.min(1024, B.W - 2 * t - 256), height: Math.min(h, 2048) });
      if (opt(p, 'windows', true) && B.H - 2 * t >= 1280) for (const side of ['east', 'west']) B.conn({ id: 'window_' + side, type: 'window', between: [{ outer: out }, ''], side, width: 512, sill: 640, height: 640 });
      if (p.loot) B.thing({ thing: p.loot, room: '', spot: 'north' });
    },
  });
  def({
    name: 'tower', aliases: ['watchtower', 'lookout'], group: 'Building',
    desc: 'A tall stone tower with a lift at the front that carries you to a walled lookout on top: high ground.',
    options: { size: [1536, 'width of the tower (square)'], height: [3072, 'height of the top'], lift: [true, 'a lift up at the front'], parapet: [512, 'height of the low wall around the top (0 for none)'],
      loot: [null, 'a thing on top, like "tommy gun"'], theme: [null, 'look'] },
    size: (p) => { const s = opt(p, 'size', 1536, 1024, 8192); return [s, s + 768]; },
    build(B, p) {
      const s = B.W, h = opt(p, 'height', 3072, 512, 16384), par = opt(p, 'parapet', 512, 0, 2048), lw = 768;
      // the top: the whole tower except the lift shaft in front
      B.room({ id: '', rect: [0, 0, s, s], raise: h, theme: p.theme, tex: { edge: p.wall || 'stone_blocks' } });
      if (par) {
        const pt = 128, gap0 = (s - lw) / 2;
        B.room({ id: 'parapet', rects: [[0, 0, s, pt], [0, pt, pt, s], [s - pt, pt, s, s], [pt, s - pt, gap0, s], [gap0 + lw, s - pt, s - pt, s]], in: '', raise: par });
      }
      if (opt(p, 'lift', true)) {
        const x0 = (s - lw) / 2;
        B.room({ id: 'lift', rect: [x0, s, x0 + lw, s + lw], lift: { by: h, wait: 4, speed: Math.max(1, Math.round(h / 1024)) }, tex: { edge: 'metal_dark', floor: 'metal_grating' } });
      }
      if (p.loot) B.thing({ thing: p.loot, room: '', spot: 'center' });
    },
  });
  def({
    name: 'manor', aliases: ['mansion', 'villa'], group: 'Building',
    desc: 'A big house: a two-storey-high hall with a balcony (stairs up, high ground), four side rooms with doors, and a front door.',
    options: { size: [[6144, 5120], 'outside size'], height: [3584, 'hall height'], outside: [null, 'the room the front door opens to'], theme: ['manor', 'look'], loot: [true, 'weapons and health inside'] },
    size: (p) => sizeOpt(p, [6144, 5120]),
    build(B, p) {
      const W = B.W, H = B.H, t = 128, hh = opt(p, 'height', 3584, 2560, 8192), th = p.theme || 'manor';
      const sideW = Math.max(1536, Math.round(W * 0.25));
      // hall in the middle, two rooms each side
      const hx0 = sideW + t, hx1 = W - sideW - t;
      B.room({ id: '', rect: [hx0, t, hx1, H - t], height: hh, theme: th, light: 4, walls: t });
      const mid = Math.round(H / 2);
      const side = [['nw', t, t, sideW, mid - t / 2], ['sw', t, mid + t / 2, sideW, H - t], ['ne', W - sideW, t, W - t, mid - t / 2], ['se', W - sideW, mid + t / 2, W - t, H - t]];
      for (const [n, x0, y0, x1, y1] of side) {
        B.room({ id: n, rect: [x0, y0, x1, y1], height: 2048, theme: th, light: 10, walls: t });
        B.conn({ id: 'door_' + n, type: 'door', between: ['', n], width: 768, height: 1792 });
      }
      // balcony along the back (north) wall, stairs up on the west side of the hall
      const bal = 1024, bh = Math.min(1536, hh - 1536);
      B.room({ id: 'balcony', rect: [hx0, t, hx1, t + bal], in: '', floor: bh, tex: { edge: 'wood_dark' }, light: 2 });
      // a grand staircase in the middle, up to the balcony (clear of the side doors)
      const sx = Math.round((hx0 + hx1) / 2 - 512);
      B.room({ id: 'stairs', rect: [sx, t + bal, sx + 1024, t + bal + Math.max(1536, Math.ceil(bh / 192) * 256)], in: '', stairs: { dir: 'north', rise: bh } });
      const out = outsideOf(p);
      if (out) B.conn({ id: 'door', type: 'door', between: [{ outer: out }, ''], side: 'south', width: 1024 });
      else B.note('no "outside" or "in": the manor has no front door');
      if (opt(p, 'loot', true)) {
        B.thing({ thing: 'tommy gun', room: 'balcony', spot: 'center' });
        B.thing({ thing: 'doctors bag', room: 'nw' });
        B.thing({ thing: 'shotgun', room: 'se' });
        B.thing({ thing: 'box of shells', room: 'sw' });
        B.thing({ thing: 'bullet drum', room: 'ne' });
        B.thing({ thing: 'chandelier', room: '', spot: 'center', on: 'ceiling' });
      }
    },
  });
  def({
    name: 'chapel', aliases: ['church'], group: 'Building',
    desc: 'A chapel: a tall nave with rows of pews, a raised altar at the back with candles, and a door at the front.',
    options: { size: [[3072, 5120], 'outside size'], height: [3072, 'height'], outside: [null, 'the room the door opens to'], loot: ['life essence', 'a thing on the altar'] },
    size: (p) => sizeOpt(p, [3072, 5120]),
    build(B, p) {
      const W = B.W, H = B.H, t = 128;
      B.room({ id: '', rect: [t, t, W - t, H - t], walls: t, height: opt(p, 'height', 3072, 2048, 8192), theme: 'church', light: 6, flicker: 'candle' });
      B.room({ id: 'altar', rect: [t, t, W - t, t + 1024], in: '', raise: 256, floor_tex: 'rug', tex: { edge: 'marble_light' } });
      const aisle = 768, pw = Math.round((W - 2 * t - aisle) / 2) - 256;
      for (let y = t + 1536, i = 0; y + 256 < H - t - 1024; y += 640, i++) {
        B.room({ id: 'pew_w' + i, rect: [t + 256, y, t + 256 + pw, y + 256], in: '', raise: 160, floor_tex: 'wood_dark', tex: { edge: 'wood_dark' } });
        B.room({ id: 'pew_e' + i, rect: [W - t - 256 - pw, y, W - t - 256, y + 256], in: '', raise: 160, floor_tex: 'wood_dark', tex: { edge: 'wood_dark' } });
      }
      B.thing({ thing: 'candelabra', room: 'altar', spot: 'nw' });
      B.thing({ thing: 'candelabra', room: 'altar', spot: 'ne' });
      if (p.loot) B.thing({ thing: p.loot, room: 'altar', spot: 'center' });
      const out = outsideOf(p);
      if (out) B.conn({ id: 'door', type: 'door', between: [{ outer: out }, ''], side: 'south', width: 1024, tex: 'door_carved' });
      if (out) for (const side of ['east', 'west']) B.conn({ id: 'window_' + side, type: 'window', between: [{ outer: out }, ''], side, width: 512, sill: 1024, height: 1280, bars: 'stained_glass' });
    },
  });
  def({
    name: 'crypt', aliases: ['tomb', 'mausoleum'], group: 'Building',
    desc: 'A dark burial vault: stone tombs in rows, candles, cobwebs and a heavy door. Optional sleeping zombies.',
    options: { size: [[3072, 3072], 'outside size'], outside: [null, 'the room the door opens to'], zombies: [0, 'sleeping zombies inside'], key: [null, 'a key the door needs, like "skull"'] },
    size: (p) => sizeOpt(p, [3072, 3072]),
    build(B, p) {
      const W = B.W, H = B.H, t = 128;
      B.room({ id: '', rect: [t, t, W - t, H - t], walls: t, height: 2048, theme: 'crypt', light: 18 });
      let n = 0;
      for (let y = t + 512; y + 768 <= H - t - 1024; y += 1280) for (const x of [t + 384, W - t - 384 - 640]) B.room({ id: 'tomb' + n++, rect: [x, y, x + 640, y + 768], in: '', raise: 448, floor_tex: 'stone_dark', tex: { edge: 'carved_stone' } });
      B.thing({ thing: 'candles', room: '', spot: 'nw' });
      B.thing({ thing: 'candles', room: '', spot: 'ne' });
      B.thing({ thing: 'skull pile', room: '', spot: 'north' });
      for (let i = 0; i < opt(p, 'zombies', 0, 0, 8); i++) B.thing({ thing: 'sleeping zombie', room: '', spot: ['nw', 'ne', 'center', 'north', 'west', 'east', 'sw', 'se'][i] });
      const out = outsideOf(p);
      if (out) B.conn({ id: 'door', type: 'door', between: [{ outer: out }, ''], side: 'south', width: 1024, tex: 'door_iron', key: p.key || undefined, speed: 2, sound: 'stone' });
    },
  });
  def({
    name: 'warehouse', aliases: ['barn', 'storehouse'], group: 'Building',
    desc: 'A big shed full of crate stacks you can climb (low, medium, high), with a catwalk along the back wall reached by a lift.',
    options: { size: [[5120, 4096], 'outside size'], height: [3072, 'inside height'], outside: [null, 'the room the doors open to'], seed: [1, 'changes where the crates go'] },
    size: (p) => sizeOpt(p, [5120, 4096]),
    build(B, p) {
      const W = B.W, H = B.H, t = 128, hh = opt(p, 'height', 3072, 2048, 8192), R = rng(p.seed || 1);
      B.room({ id: '', rect: [t, t, W - t, H - t], walls: t, height: hh, theme: 'warehouse', light: 6 });
      const cw = 1536;
      B.room({ id: 'catwalk', rect: [t, t, W - t, t + 768], in: '', floor: cw, floor_tex: 'metal_grating', tex: { edge: 'metal_frame' } });
      B.room({ id: 'lift', rect: [W - t - 768, t + 768, W - t, t + 1536], in: '', lift: { to: cw, wait: 3 }, tex: { edge: 'metal_dark', floor: 'diamond_plate' } });
      // crate stacks: a step (384), then 768, then 1152: each one can be climbed from the one before
      let n = 0;
      for (let gx = t + 384; gx + 1024 <= W - t - 1152; gx += 1536) {
        for (let gy = t + 1280; gy + 1024 <= H - t - 384; gy += 1408) {
          const tall = R() < 0.6;
          B.room({ id: 'crate' + n, rect: [gx, gy, gx + 512, gy + 512], in: '', raise: 384, floor_tex: 'crate', tex: { edge: 'crate' } });
          B.room({ id: 'crate' + n + 'b', rect: [gx + 512, gy, gx + 1024, gy + 512], in: '', raise: 768, floor_tex: 'crate', tex: { edge: 'crate2' } });
          if (tall) B.room({ id: 'crate' + n + 'c', rect: [gx + 512, gy + 512, gx + 1024, gy + 1024], in: '', raise: 1152, floor_tex: 'crate', tex: { edge: 'crate_grey' } });
          n++;
        }
      }
      B.thing({ thing: 'tommy gun', room: 'catwalk', spot: 'west' });
      B.thing({ thing: 'tnt bundle', room: '', spot: 'sw' });
      const out = outsideOf(p);
      if (out) {
        B.conn({ id: 'door', type: 'door', between: [{ outer: out }, ''], side: 'south', width: 1536, height: 2048, tex: 'door_barn' });
        B.conn({ id: 'door_west', type: 'door', between: [{ outer: out }, ''], side: 'west', width: 1024, tex: 'door_barn' });
      }
    },
  });

  // ======================================== outdoors =============================================
  def({
    name: 'courtyard', aliases: ['yard', 'plaza', 'square'], group: 'Outdoor',
    desc: 'An open-air paved square under the sky with a fountain in the middle and trees in the corners.',
    options: { size: [[6144, 6144], 'size'], fountain: [true, 'a fountain in the middle'], trees: [true, 'trees in the corners'], floor_tex: ['flagstones', 'the ground'] },
    size: (p) => sizeOpt(p, [6144, 6144]),
    build(B, p) {
      const W = B.W, H = B.H;
      B.room({ id: '', rect: [0, 0, W, H], sky: true, floor_tex: p.floor_tex || 'flagstones', theme: p.theme });
      if (opt(p, 'fountain', true) && W >= 3072 && H >= 3072) {
        const cx = W / 2, cy = H / 2;
        B.room({ id: 'fountain', circle: { center: [cx, cy], radius: 896, sides: 16 }, in: '', raise: 320, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
        B.room({ id: 'basin', circle: { center: [cx, cy], radius: 768, sides: 16 }, in: 'fountain', sink: 448, water: true });
        B.thing({ thing: 'fountain spray', room: 'basin', spot: 'center' });
      }
      if (opt(p, 'trees', true)) for (const s of ['nw', 'ne', 'sw', 'se']) B.thing({ thing: 'pine tree', room: '', spot: s });
    },
  });
  def({
    name: 'garden', aliases: ['park', 'gardens'], group: 'Outdoor',
    desc: 'A big garden under the sky: lawns, paths in a cross, hedges to hide behind, trees, statues and a gazebo in the middle.',
    options: { size: [[8192, 8192], 'size'], hedges: [true, 'hedge blocks (too high to jump)'], gazebo: [true, 'a roofed gazebo in the middle'], seed: [1, 'changes the trees'] },
    size: (p) => sizeOpt(p, [8192, 8192]),
    build(B, p) {
      const W = B.W, H = B.H, R = rng(p.seed || 1), pw = 768;
      B.room({ id: '', rect: [0, 0, W, H], sky: true, floor_tex: 'grass', theme: 'garden' });
      // paths: one each way through the middle
      const cx = Math.round(W / 2), cy = Math.round(H / 2);
      B.room({ id: 'path_ns', rect: [cx - pw / 2, 0, cx + pw / 2, H], in: '', floor_tex: 'flagstones' });
      B.room({ id: 'path_ew', rect: [0, cy - pw / 2, W, cy + pw / 2], in: '', floor_tex: 'flagstones' });
      // hedges: L-shaped blocks in each quarter
      if (opt(p, 'hedges', true)) {
        let n = 0;
        for (const [qx, qy] of [[0, 0], [1, 0], [0, 1], [1, 1]]) {
          const x0 = qx ? cx + pw / 2 + 768 : 768, y0 = qy ? cy + pw / 2 + 768 : 768;
          const x1 = qx ? W - 768 : cx - pw / 2 - 768, y1 = qy ? H - 768 : cy - pw / 2 - 768;
          if (x1 - x0 < 1536 || y1 - y0 < 1536) continue;
          const hx = qx ? x0 : x1 - 256, hy = qy ? y0 : y1 - 256;
          B.room({ id: 'hedge' + n++, rect: [Math.min(x0, x1), hy, Math.max(x0, x1), hy + 256], in: '', raise: 1536, floor_tex: 'grass3', tex: { edge: 'ivy' } });
          B.room({ id: 'hedge' + n++, rect: [hx, Math.min(y0, y1), hx + 256, Math.max(y0, y1)], in: '', raise: 1536, floor_tex: 'grass3', tex: { edge: 'ivy' } });
          const tx = (x0 + x1) / 2, ty = (y0 + y1) / 2;
          B.thing({ thing: R() < 0.5 ? 'pine tree' : 'cypress', room: '', at: [tx + (R() - 0.5) * 512, ty + (R() - 0.5) * 512] });
          B.thing({ thing: 'angel statue', room: '', at: [qx ? x1 - 256 : x0 + 256, qy ? y1 - 256 : y0 + 256] });
        }
      }
      if (opt(p, 'gazebo', true)) {
        B.room({ id: 'gazebo', rect: [cx - 1024, cy - 1024, cx + 1024, cy + 1024], in: '', raise: 128, height: 2048, floor_tex: 'marble', tex: { ceiling: 'wood_dark', edge: 'marble_light' }, light: 6 });
        for (const [sx, sy] of [[-1, -1], [1, -1], [-1, 1], [1, 1]]) {
          const px = cx + sx * 832, py = cy + sy * 832;
          B.room({ id: `pillar${sx}${sy}`, rect: [px - 96, py - 96, px + 96, py + 96], in: 'gazebo', solid: true, wall: 'marble_light' });
        }
      }
      for (let i = 0; i < 6; i++) B.thing({ thing: ['pine tree', 'bush', 'cypress', 'dead tree'][Math.floor(R() * 4)], room: '', at: [256 + R() * (W - 512), (i % 2 ? 384 : H - 384)] });
    },
  });
  def({
    name: 'hedge maze', aliases: ['maze', 'labyrinth'], group: 'Outdoor',
    desc: 'A maze of hedges too tall to jump, under the sky. Every corridor is wide enough to fight in; the same seed gives the same maze.',
    options: { cells: [[6, 6], 'cells [across, down]'], cell: [1280, 'size of one cell'], seed: [1, 'which maze'], hedge: [1536, 'hedge height (1536 and up can\'t be jumped onto)'], loot: ['life essence', 'a thing in the middle'] },
    size: (p) => { const c = p.cells ? (isPoint(p.cells) ? p.cells : [+p.cells, +p.cells]) : [6, 6]; const s = opt(p, 'cell', 1280, 768, 4096); return [c[0] * s + 256, c[1] * s + 256]; },
    build(B, p) {
      const c = p.cells ? (isPoint(p.cells) ? p.cells.map(Number) : [+p.cells, +p.cells]) : [6, 6];
      const nx = clamp(Math.round(c[0]), 2, 24), ny = clamp(Math.round(c[1]), 2, 24), s = opt(p, 'cell', 1280, 768, 4096), hh = opt(p, 'hedge', 1536, 768, 8192), hw = 256;
      const R = rng(p.seed || 1);
      B.room({ id: '', rect: [0, 0, B.W, B.H], sky: true, floor_tex: 'grass2', theme: 'garden' });
      // walls between cells: depth-first maze
      const vis = new Set(), right = new Set(), down = new Set();
      const stack = [[0, 0]]; vis.add('0,0');
      while (stack.length) {
        const [x, y] = stack[stack.length - 1];
        const nb = [[1, 0], [-1, 0], [0, 1], [0, -1]].map(([dx, dy]) => [x + dx, y + dy]).filter(([a, b]) => a >= 0 && b >= 0 && a < nx && b < ny && !vis.has(a + ',' + b));
        if (!nb.length) { stack.pop(); continue; }
        const [a, b] = nb[Math.floor(R() * nb.length)];
        if (a !== x) right.add(Math.min(a, x) + ',' + y); else down.add(x + ',' + Math.min(b, y));
        vis.add(a + ',' + b); stack.push([a, b]);
      }
      const o = 128, rects = [];
      const hedge = (x0, y0, x1, y1) => rects.push([x0, y0, x1, y1].map(Math.round));
      // the outside border, open in the middle of the south and north sides (the way in and out)
      const gs = Math.floor(nx / 2);
      hedge(0, 0, o + gs * s, o); hedge(o + (gs + 1) * s, 0, B.W, o);
      hedge(0, B.H - o, o + gs * s, B.H); hedge(o + (gs + 1) * s, B.H - o, B.W, B.H);
      hedge(0, o, o, B.H - o); hedge(B.W - o, o, B.W, B.H - o);
      for (let y = 0; y < ny; y++) for (let x = 0; x < nx; x++) {
        const X = o + x * s, Y = o + y * s;
        if (x < nx - 1 && !right.has(x + ',' + y)) hedge(X + s - hw / 2, Y - (y ? hw / 2 : 0), X + s + hw / 2, Y + s + (y < ny - 1 ? hw / 2 : 0));
        if (y < ny - 1 && !down.has(x + ',' + y)) hedge(X - (x ? hw / 2 : 0), Y + s - hw / 2, X + s + (x < nx - 1 ? hw / 2 : 0), Y + s + hw / 2);
      }
      B.room({ id: 'hedges', rects, in: '', raise: hh, floor_tex: 'grass3', tex: { edge: 'ivy' } });
      if (p.loot) B.thing({ thing: p.loot, room: '', at: [o + gs * s + s / 2, o + Math.floor(ny / 2) * s + s / 2] });
    },
  });
  def({
    name: 'graveyard', aliases: ['cemetery'], group: 'Outdoor',
    desc: 'A graveyard under the sky: rows of headstones, open graves, dead trees and a little crypt at the back.',
    options: { size: [[6144, 5120], 'size'], crypt: [true, 'a crypt at the back'], seed: [1, 'changes the stones'], zombies: [0, 'earth zombies in the graves'] },
    size: (p) => sizeOpt(p, [6144, 5120]),
    build(B, p) {
      const W = B.W, H = B.H, R = rng(p.seed || 1);
      B.room({ id: '', rect: [0, 0, W, H], sky: true, floor_tex: 'dirt', theme: 'crypt', light: 10 });
      const stones = ['headstone', 'headstone 2', 'headstone 3', 'headstone 4', 'grave cross', 'tombstone'];
      let g = 0;
      const y0 = opt(p, 'crypt', true) ? 2304 : 512;
      for (let y = y0; y + 512 < H - 512; y += 896) for (let x = 512; x + 512 < W - 512; x += 896) {
        const r = R();
        if (r < 0.15 && g < 8) { B.room({ id: 'grave' + g, rect: [x, y, x + 384, y + 640], in: '', sink: 384, floor_tex: 'earth_weeds' }); if (g < opt(p, 'zombies', 0, 0, 8)) B.thing({ thing: 'earth zombie', room: 'grave' + g }); g++; }
        else if (r < 0.85) B.thing({ thing: stones[Math.floor(R() * stones.length)], room: '', at: [x + 192, y + 192], facing: 'south' });
        else B.thing({ thing: 'dead tree', room: '', at: [x + 192, y + 192] });
      }
      if (opt(p, 'crypt', true)) {
        const cw = 2048, x0 = Math.round(W / 2 - cw / 2);
        B.room({ id: 'crypt', rect: [x0 + 128, 128 + 128, x0 + cw - 128, 1792], walls: 128, in: '', height: 1792, theme: 'crypt', light: 20 });
        B.conn({ id: 'crypt_door', type: 'door', between: ['', 'crypt'], side: 'south', width: 768, tex: 'door_iron' });
        B.thing({ thing: 'candles', room: 'crypt' });
      }
    },
  });
  def({
    name: 'arena', aliases: ['fighting ground', 'battlefield', 'killing floor'], group: 'Outdoor',
    desc: 'A huge open fighting ground under the sky: cover blocks, a central raised platform, high corner towers with ramps, weapons spread out.',
    options: { size: [[12288, 12288], 'size'], cover: [true, 'blocks to hide behind'], towers: [true, 'raised corner platforms with ramps'], weapons: [true, 'weapons and ammo'], seed: [1, 'changes the cover'] },
    size: (p) => sizeOpt(p, [12288, 12288]),
    build(B, p) {
      const W = B.W, H = B.H, R = rng(p.seed || 1), cx = W / 2, cy = H / 2;
      B.room({ id: '', rect: [0, 0, W, H], sky: true, floor_tex: p.floor_tex || 'cobbles', theme: p.theme });
      // the middle: a raised round platform with four ramps
      const pr = Math.min(W, H) * 0.09;
      B.room({ id: 'center', rect: [cx - pr, cy - pr, cx + pr, cy + pr], in: '', raise: 512, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
      const rl = 1536, rw = 768;
      B.room({ id: 'ramp_n', rect: [cx - rw / 2, cy - pr - rl, cx + rw / 2, cy - pr], in: '', slope: { dir: 'south', rise: 512 }, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
      B.room({ id: 'ramp_s', rect: [cx - rw / 2, cy + pr, cx + rw / 2, cy + pr + rl], in: '', slope: { dir: 'north', rise: 512 }, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
      B.room({ id: 'ramp_w', rect: [cx - pr - rl, cy - rw / 2, cx - pr, cy + rw / 2], in: '', slope: { dir: 'east', rise: 512 }, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
      B.room({ id: 'ramp_e', rect: [cx + pr, cy - rw / 2, cx + pr + rl, cy + rw / 2], in: '', slope: { dir: 'west', rise: 512 }, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
      if (opt(p, 'towers', true)) {
        const ts = 1536, th = 1536, m = 768;
        for (const [n, x, y, rd] of [['nw', m, m, 'east'], ['ne', W - m - ts, m, 'south'], ['sw', m, H - m - ts, 'north'], ['se', W - m - ts, H - m - ts, 'west']]) {
          B.room({ id: 'tower_' + n, rect: [x, y, x + ts, y + ts], in: '', raise: th, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
          // a long ramp leading up to it (rise of 1536 over 4096: walkable)
          const L = 4096;
          if (rd === 'east') B.room({ id: 'tramp_' + n, rect: [x + ts, y, x + ts + L, y + 768], in: '', slope: { dir: 'west', rise: th }, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
          if (rd === 'south') B.room({ id: 'tramp_' + n, rect: [x + ts - 768, y + ts, x + ts, y + ts + L], in: '', slope: { dir: 'north', rise: th }, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
          if (rd === 'north') B.room({ id: 'tramp_' + n, rect: [x, y - L, x + 768, y], in: '', slope: { dir: 'south', rise: th }, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
          if (rd === 'west') B.room({ id: 'tramp_' + n, rect: [x - L, y + ts - 768, x, y + ts], in: '', slope: { dir: 'east', rise: th }, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
        }
      }
      if (opt(p, 'cover', true)) {
        let n = 0;
        for (let i = 0; i < 40 && n < 14; i++) {
          const w = 512 + Math.floor(R() * 3) * 256, d = 256 + Math.floor(R() * 2) * 256;
          const x = 1024 + R() * (W - 2048 - w), y = 1024 + R() * (H - 2048 - d);
          // keep clear of the middle, the ramps and the corners
          if (Math.abs(x + w / 2 - cx) < pr + 2048 && Math.abs(y + d / 2 - cy) < pr + 2048) continue;
          if ((x < 6400 || x > W - 6400 - w) && (y < 2560 || y > H - 2560 - d)) continue;
          if ((y < 6400 || y > H - 6400 - d) && (x < 2560 || x > W - 2560 - w)) continue;
          const rot = R() < 0.5;
          B.room({ id: 'cover' + n++, rect: rot ? [x, y, x + d, y + w] : [x, y, x + w, y + d], in: '', raise: 768 + Math.floor(R() * 2) * 256, floor_tex: 'stone_blocks', tex: { edge: 'stone_blocks' } });
        }
      }
      if (opt(p, 'weapons', true)) {
        B.thing({ thing: 'tesla cannon', room: 'center' });
        for (const [n, w] of [['nw', 'tommy gun'], ['ne', 'shotgun'], ['sw', 'napalm launcher'], ['se', 'flare gun']]) if (opt(p, 'towers', true)) B.thing({ thing: w, room: 'tower_' + n });
        for (const s of ['north', 'south', 'east', 'west']) B.thing({ thing: s === 'north' || s === 'south' ? 'box of shells' : 'bullet drum', room: '', spot: s });
        B.thing({ thing: 'life essence', room: '', at: [cx, H * 0.25] });
        B.thing({ thing: 'life essence', room: '', at: [cx, H * 0.75] });
      }
    },
  });
  def({
    name: 'pool', aliases: ['pond', 'water pool', 'reservoir'], group: 'Outdoor',
    desc: 'A sunken pool of water (or lava, blood, slime) with steps down at one end. Put it "in" a room.',
    options: { size: [[3072, 2048], 'size'], depth: [512, 'how far down the bottom is'], liquid: ['water', 'water, lava, blood or slime'] },
    size: (p) => sizeOpt(p, [3072, 2048]),
    build(B, p) {
      const W = B.W, H = B.H, d = opt(p, 'depth', 512, 64, 4096), liq = lower(p.liquid || 'water');
      B.room({ id: '', rect: [0, 0, W, H], sink: d, liquid: liq, tex: { edge: 'stone_blocks' } });
      if (liq === 'water' || liq === 'blood') B.room({ id: 'steps', rect: [0, H - 768, 1024, H], in: '', stairs: { dir: 'south', rise: d } });
    },
  });
  def({
    name: 'bridge', aliases: ['walkway', 'chasm'], group: 'Outdoor',
    desc: 'A deep pit (or lava, or water) crossed by a narrow bridge from north to south. Put it "in" a room.',
    options: { size: [[3072, 4096], 'size of the pit'], width: [768, 'bridge width'], depth: [2048, 'depth of the pit'], below: ['pit', 'pit, lava or water'], rails: [true, 'low rails along the bridge'] },
    size: (p) => sizeOpt(p, [3072, 4096]),
    build(B, p) {
      const W = B.W, H = B.H, bw = opt(p, 'width', 768, 512, 4096), d = opt(p, 'depth', 2048, 256, 16384), below = lower(p.below || 'pit');
      B.room({ id: '', rect: [0, 0, W, H], sink: d, liquid: below === 'pit' ? undefined : below, floor_tex: below === 'pit' ? 'rock_dark' : undefined, tex: { edge: 'rock_dark' } });
      const x0 = Math.round(W / 2 - bw / 2);
      B.room({ id: 'deck', rect: [x0, 0, x0 + bw, H], in: '', raise: d, floor_tex: 'wood_planks', tex: { edge: 'wood_dark' } });
      if (opt(p, 'rails', true)) for (const [n, x] of [['rail_w', x0], ['rail_e', x0 + bw - 64]]) B.room({ id: n, rect: [x, 0, x + 64, H], in: 'deck', raise: 512, floor_tex: 'wood_dark', tex: { edge: 'wood_dark' } });
    },
  });

  // ======================================== pieces ===============================================
  def({
    name: 'stairs', aliases: ['staircase', 'steps'], group: 'Piece',
    desc: 'A straight staircase going up toward the north (turn it with "facing"). Each step is at most 256 high.',
    options: { size: [[1024, 2048], 'size [width, length]'], rise: [768, 'how much higher the top is'], floor: [null, 'height of the bottom'] },
    size: (p) => sizeOpt(p, [1024, 2048]),
    build(B, p) {
      const rise = opt(p, 'rise', 768, -8192, 8192);
      const r = { id: '', rect: [0, 0, B.W, B.H], stairs: { dir: 'north', rise, count: Math.max(1, Math.ceil(Math.abs(rise) / 192)) } };
      if (p.floor !== undefined) r.floor = +p.floor;
      if (p.height !== undefined) r.height = +p.height;
      B.room(r);
    },
  });
  def({
    name: 'ramp', aliases: ['slope'], group: 'Piece',
    desc: 'A smooth ramp going up toward the north.',
    options: { size: [[1024, 2048], 'size [width, length]'], rise: [512, 'how much higher the top is'], floor: [null, 'height of the bottom'] },
    size: (p) => sizeOpt(p, [1024, 2048]),
    build(B, p) {
      const r = { id: '', rect: [0, 0, B.W, B.H], slope: { floor: { dir: 'north', rise: opt(p, 'rise', 512, -8192, 8192) } } };
      if (p.floor !== undefined) r.floor = +p.floor;
      B.room(r);
    },
  });
  def({
    name: 'platform', aliases: ['ledge', 'balcony', 'sniper perch', 'perch'], group: 'Piece',
    desc: 'A raised platform for high ground, with stairs up its south side (or a lift with "lift": true). Put it "in" a room.',
    options: { size: [[2048, 2048], 'size of the top'], height: [1024, 'how high the top is'], lift: [false, 'a lift instead of stairs'], loot: [null, 'a thing on top'] },
    size: (p) => { const s = sizeOpt(p, [2048, 2048]); return [s[0], s[1] + (p.lift ? 768 : Math.max(1024, Math.ceil(opt(p, 'height', 1024, 128, 16384) / 192) * 192))]; },
    build(B, p) {
      const h = opt(p, 'height', 1024, 128, 16384), s = sizeOpt(p, [2048, 2048]);
      B.room({ id: '', rect: [0, 0, s[0], s[1]], raise: h, tex: { edge: p.edge || 'stone_blocks' }, floor_tex: p.floor_tex });
      const x0 = Math.round(s[0] / 2 - 384);
      if (p.lift) B.room({ id: 'lift', rect: [x0, s[1], x0 + 768, s[1] + 768], lift: { by: h, wait: 3 }, tex: { edge: 'metal_dark' } });
      else B.room({ id: 'stairs', rect: [x0, s[1], x0 + 768, B.H], stairs: { dir: 'north', rise: h } });
      if (p.loot) B.thing({ thing: p.loot, room: '' });
    },
  });
  def({
    name: 'lift', aliases: ['elevator'], group: 'Piece',
    desc: 'A lift pad: stand on it and press use to ride up; it comes back down after a few seconds.',
    options: { size: [768, 'width (square)'], rise: [1024, 'how far up it goes'], wait: [3, 'seconds at the top'], speed: [2, 'seconds to move'] },
    size: (p) => { const s = opt(p, 'size', 768, 512, 4096); return [s, s]; },
    build(B, p) { B.room({ id: '', rect: [0, 0, B.W, B.H], lift: { by: opt(p, 'rise', 1024, 64, 16384), wait: opt(p, 'wait', 3, 0, 400), speed: opt(p, 'speed', 2, 0, 400) }, tex: { edge: 'metal_dark', floor: 'metal_grating' } }); },
  });
  def({
    name: 'pillars', aliases: ['colonnade', 'columns', 'pillar row'], group: 'Piece',
    desc: 'A row (or grid) of stone pillars from floor to ceiling. Put it "in" a room.',
    options: { count: [[4, 1], 'pillars [across, down]'], spacing: [1024, 'distance between pillars'], width: [256, 'pillar width'], tex: ['stone_column', 'pillar texture'] },
    size: (p) => { const c = isPoint(p.count) ? p.count.map(Number) : [+(p.count || 4), 1]; const s = opt(p, 'spacing', 1024, 256, 8192), w = opt(p, 'width', 256, 64, 2048); return [(c[0] - 1) * s + w, (c[1] - 1) * s + w]; },
    build(B, p) {
      const c = isPoint(p.count) ? p.count.map(Number) : [+(p.count || 4), 1];
      const s = opt(p, 'spacing', 1024, 256, 8192), w = opt(p, 'width', 256, 64, 2048);
      for (let j = 0; j < c[1]; j++) for (let i = 0; i < c[0]; i++) B.room({ id: `p${i}_${j}`, rect: [i * s, j * s, i * s + w, j * s + w], solid: true, wall: p.tex || 'stone_column', in: p.in !== undefined ? String(p.in) : undefined, inOuter: true });
    },
  });
  def({
    name: 'cover', aliases: ['crates', 'boxes'], group: 'Piece',
    desc: 'Crates and blocks to hide behind, scattered over an area. Put it "in" a room.',
    options: { size: [[4096, 4096], 'area to scatter over'], count: [6, 'how many'], height: [768, 'block height (up to 1152 can be jumped onto; 1536 and up can\'t)'], seed: [1, 'changes the layout'] },
    size: (p) => sizeOpt(p, [4096, 4096]),
    build(B, p) {
      const R = rng(p.seed || 1), n = opt(p, 'count', 6, 1, 64), h = opt(p, 'height', 768, 128, 4096), placed = [];
      for (let i = 0, made = 0; i < n * 20 && made < n; i++) {
        const w = 512 + Math.floor(R() * 2) * 256, d = 512;
        const x = Math.round(R() * (B.W - w) / 64) * 64, y = Math.round(R() * (B.H - d) / 64) * 64;
        if (placed.some((q) => x < q[2] + 512 && x + w + 512 > q[0] && y < q[3] + 512 && y + d + 512 > q[1])) continue;
        placed.push([x, y, x + w, y + d]);
        B.room({ id: 'c' + made, rect: [x, y, x + w, y + d], raise: made % 3 === 0 ? Math.min(h, 384) : h, floor_tex: 'crate', tex: { edge: ['crate', 'crate2', 'crate_grey'][made % 3] }, in: p.in !== undefined ? String(p.in) : undefined, inOuter: true });
        made++;
      }
    },
  });
  def({
    name: 'pit', aliases: ['hole', 'trench'], group: 'Piece',
    desc: 'A hole in the floor. Deep ones (over 1024) are a long fall; add "lava": true to make it deadly.',
    options: { size: [[1536, 1536], 'size'], depth: [512, 'how deep'], lava: [false, 'lava at the bottom'] },
    size: (p) => sizeOpt(p, [1536, 1536]),
    build(B, p) { B.room({ id: '', rect: [0, 0, B.W, B.H], sink: opt(p, 'depth', 512, 64, 16384), lava: p.lava ? true : undefined, floor_tex: p.lava ? undefined : 'rock_dark', tex: { edge: 'rock_dark' } }); },
  });
  def({
    name: 'corridor', aliases: ['hallway', 'passage'], group: 'Piece',
    desc: 'A long corridor running north-south with alcoves on both sides (good for ambushes). Connect its ends with doors or openings.',
    options: { size: [[1024, 6144], 'size [width, length]'], alcoves: [true, 'little alcoves on the sides'], light: [12, 'shade'], torches: [true, 'torches in the alcoves'] },
    size: (p) => { const s = sizeOpt(p, [1024, 6144]); return [s[0] + (opt(p, 'alcoves', true) ? 1024 : 0), s[1]]; },
    build(B, p) {
      const s = sizeOpt(p, [1024, 6144]), al = opt(p, 'alcoves', true) ? 512 : 0;
      B.room({ id: '', rect: [al, 0, al + s[0], s[1]], height: 2048, light: opt(p, 'light', 12, -128, 127) });
      if (al) for (let y = 1024, i = 0; y + 768 < s[1] - 512; y += 1536, i++) {
        B.room({ id: 'alcove_w' + i, rect: [0, y, al, y + 768], height: 1792 });
        B.room({ id: 'alcove_e' + i, rect: [al + s[0], y, 2 * al + s[0], y + 768], height: 1792 });
        if (opt(p, 'torches', true) && i % 2 === 0) B.thing({ thing: 'torch', room: 'alcove_w' + i, spot: 'west' });
      }
    },
  });
  def({
    name: 'hall', aliases: ['great hall', 'room', 'pillared hall'], group: 'Piece',
    desc: 'A big room with two rows of pillars, torches and a chandelier.',
    options: { size: [[4096, 6144], 'size'], height: [3072, 'height'], pillars: [true, 'two rows of pillars'], theme: [null, 'look'] },
    size: (p) => sizeOpt(p, [4096, 6144]),
    build(B, p) {
      const W = B.W, H = B.H;
      B.room({ id: '', rect: [0, 0, W, H], height: opt(p, 'height', 3072, 1280, 16384), theme: p.theme, light: 6 });
      if (opt(p, 'pillars', true) && W >= 3072) for (let y = 1024, i = 0; y + 256 < H - 768; y += 1536, i++) for (const x of [768, W - 1024]) B.room({ id: `pillar${i}_${x}`, rect: [x, y, x + 256, y + 256], in: '', solid: true, wall: 'stone_column' });
      B.thing({ thing: 'torch', room: '', spot: 'west' });
      B.thing({ thing: 'torch', room: '', spot: 'east' });
    },
  });

  // ======================================== gameplay ===============================================
  def({
    name: 'secret room', aliases: ['secret', 'hidden room', 'stash'], group: 'Gameplay',
    desc: 'A hidden room behind a wall that opens when you press use on it (a secret door). Counts as a secret. Place it next to a room with "east_of" etc.',
    options: { size: [[1536, 1536], 'size'], loot: [['life seed'], 'things inside'], next_to: [null, 'the room the secret door is in (default: the room it is placed next to)'] },
    size: (p) => sizeOpt(p, [1536, 1536]),
    build(B, p) {
      B.room({ id: '', rect: [0, 0, B.W, B.H], secret: true, light: 4, height: 1792 });
      for (const t of [].concat(p.loot || ['life seed'])) B.thing({ thing: t, room: '' });
      const next = p.next_to || p.east_of || p.west_of || p.north_of || p.south_of;
      if (next !== undefined) B.conn({ id: 'door', type: 'secret door', between: [{ outer: String(next) }, ''], width: 768, height: 1536 });
      else B.note('the secret room is not next to a room, so it has no door: place it with "east_of" (or west_of, ...) a room');
    },
  });
  def({
    name: 'teleporters', aliases: ['teleporter', 'teleport pads', 'portals'], group: 'Gameplay',
    desc: 'Two teleport pads, each in its own room ("from" and "to"), that send you to each other.',
    options: { from: [null, 'room of the first pad'], to: [null, 'room of the second pad'], spot_from: ['center', 'where in "from"'], spot_to: ['center', 'where in "to"'], one_way: [false, 'only from "from" to "to"'] },
    free: true,
    size: () => [0, 0],
    build(B, p) {
      if (p.from === undefined || p.to === undefined) throw Object.assign(new Error('teleporters need "from" and "to": the two rooms'), { hint: '{"template": "teleporters", "from": "hall", "to": "tower1"}' });
      const s = 512;
      B.room({ id: 'a', size: [s, s], in: String(p.from), inOuter: true, place: p.spot_from || 'center', floor_tex: 'whirlpool', teleport: { to: 'b_land' } });
      B.room({ id: 'b', size: [s, s], in: String(p.to), inOuter: true, place: p.spot_to || 'center', floor_tex: 'whirlpool', teleport: opt(p, 'one_way', false) ? undefined : { to: 'a_land' } });
      // you land next to the other pad, not on it, so you don't bounce back
      B.room({ id: 'a_land', size: [512, 512], in: String(p.from), inOuter: true, place: p.spot_from || 'center', offset: [0, 768] });
      B.room({ id: 'b_land', size: [512, 512], in: String(p.to), inOuter: true, place: p.spot_to || 'center', offset: [0, 768] });
      B.thing({ thing: 'white glow', room: 'a' });
      B.thing({ thing: 'white glow', room: 'b' });
    },
  });
  def({
    name: 'ambush', aliases: ['monster ambush', 'trap room'], group: 'Gameplay',
    desc: 'Walking into a room makes monsters appear (from spawners at its corners). Give "room" and "monsters".',
    options: { room: [null, 'the room'], monsters: [['cultist', 'cultist'], 'what appears'], once: [true, 'only the first time'] },
    free: true,
    size: () => [0, 0],
    build(B, p) {
      if (p.room === undefined) throw Object.assign(new Error('ambush needs "room"'), { hint: '{"template": "ambush", "room": "hall", "monsters": ["axe zombie", "axe zombie"]}' });
      const spots = ['nw', 'se', 'ne', 'sw', 'north', 'south', 'east', 'west'];
      const ms = [].concat(p.monsters || ['cultist', 'cultist']);
      ms.slice(0, 8).forEach((m, i) => B.thing({ id: 'spawn' + i, thing: 'spawner', spawns: m, room: String(p.room), outer: true, spot: spots[i] }));
      B.link({ when: `enter ${p.room}`, do: 'spawn', target: ms.slice(0, 8).map((_, i) => B.ID('spawn' + i)), once: opt(p, 'once', true) });
    },
  });
  def({
    name: 'bloodbath starts', aliases: ['starts', 'spawns', 'deathmatch starts', 'player starts'], group: 'Gameplay',
    desc: 'Spreads bloodbath starts over the rooms you list (8 by default), plus a single-player start in the first.',
    options: { rooms: [null, 'list of rooms'], count: [8, 'how many starts'] },
    free: true,
    size: () => [0, 0],
    build(B, p) {
      const rooms = [].concat(p.rooms || []);
      if (!rooms.length) throw Object.assign(new Error('"bloodbath starts" needs "rooms": a list of rooms to spread them over'), { hint: '{"template": "bloodbath starts", "rooms": ["yard", "hall", "tower1"]}' });
      const n = opt(p, 'count', 8, 1, 64), spots = ['center', 'nw', 'se', 'ne', 'sw', 'north', 'south', 'east', 'west'];
      for (let i = 0; i < n; i++) B.thing({ thing: 'bloodbath start', room: String(rooms[i % rooms.length]), outer: true, spot: spots[Math.floor(i / rooms.length) % spots.length], facing: 'center' });
      B.thing({ thing: 'player start', room: String(rooms[0]), outer: true, spot: 'center' });
    },
  });
  def({
    name: 'weapons', aliases: ['loadout', 'arsenal', 'weapon spread'], group: 'Gameplay',
    desc: 'A fair set of weapons, ammo and health spread over the rooms you list, strongest in the last room.',
    options: { rooms: [null, 'list of rooms'], set: ['bloodbath', '"bloodbath" (all weapons), "light" or "heavy"'] },
    free: true,
    size: () => [0, 0],
    build(B, p) {
      const rooms = [].concat(p.rooms || []);
      if (!rooms.length) throw Object.assign(new Error('"weapons" needs "rooms": a list of rooms'), { hint: '{"template": "weapons", "rooms": ["yard", "hall"]}' });
      const sets = {
        light: ['flare gun', 'shotgun', 'box of shells', 'bullets', 'life essence', 'tnt bundle'],
        bloodbath: ['shotgun', 'flare gun', 'tommy gun', 'box of shells', 'bullet drum', 'tnt bundle', 'napalm launcher', 'gasoline', 'spray can', 'life essence', 'doctors bag', 'tesla cannon', 'tesla charge', 'body armor', 'life leech'],
        heavy: ['tommy gun', 'bullet drum', 'napalm launcher', 'gasoline', 'tesla cannon', 'tesla charge', 'life leech', 'super armor', 'life seed'],
      };
      const list = sets[lower(p.set || 'bloodbath')] || sets.bloodbath;
      const spots = ['center', 'north', 'south', 'east', 'west', 'nw', 'se', 'ne', 'sw'];
      list.forEach((t, i) => B.thing({ thing: t, room: String(rooms[Math.min(rooms.length - 1, Math.floor(i * rooms.length / list.length))]), outer: true, spot: spots[i % spots.length], respawn: 'always' }));
    },
  });
  def({
    name: 'switch door', aliases: ['remote door', 'button door'], group: 'Gameplay',
    desc: 'A switch on a wall of one room that opens a door somewhere else. Give "room" (where the switch is) and "door" (the id of a door).',
    options: { room: [null, 'room for the switch'], door: [null, 'id of the door to open'], wall: ['north', 'which wall'], look: ['lever', 'switch look'] },
    free: true,
    size: () => [0, 0],
    build(B, p) {
      if (p.room === undefined || p.door === undefined) throw Object.assign(new Error('"switch door" needs "room" and "door"'), { hint: '{"template": "switch door", "room": "hall", "door": "gate"}' });
      B.out.switches.push({ id: B.ID('switch'), room: String(p.room), wall: p.wall || 'north', look: p.look || 'lever', opens: String(p.door) });
    },
  });
  def({
    name: 'exit', aliases: ['exit room', 'level exit', 'end'], group: 'Gameplay',
    desc: 'A small room with a skull switch that ends the level. Put it next to a room and connect it with a door.',
    options: { size: [[1536, 1536], 'size'], secret: [false, 'a secret exit'] },
    size: (p) => sizeOpt(p, [1536, 1536]),
    build(B, p) {
      B.room({ id: '', rect: [0, 0, B.W, B.H], height: 2048, light: 0, floor_tex: 'checker_bloody' });
      B.switch({ id: 'switch', room: '', wall: 'north', look: 'skull portrait', kind: 'once' });
      B.link({ when: B.ID('switch'), do: opt(p, 'secret', false) ? 'secret exit' : 'exit' });
      const next = p.east_of || p.west_of || p.north_of || p.south_of;
      if (next !== undefined) B.conn({ id: 'door', type: 'door', between: [{ outer: String(next) }, ''], width: 1024, tex: 'door_red' });
    },
  });

  // ---- the public part ----------------------------------------------------------------------------------
  function get(name) {
    const k = lower(name).replace(/[_-]+/g, ' ');
    return DEFS.get(k) || DEFS.get(ALIAS.get(k)) || null;
  }
  function size(name, p) {
    const d = get(name);
    if (!d) throw new Error(`unknown template "${name}"`);
    const s = d.size(p || {});
    const k = (((FACING_TURNS[lower((p || {}).facing || (p || {}).front || 'south')] ?? Math.round((+(p || {}).rotate || 0) / 90)) % 4) + 4) % 4;
    return k % 2 ? [s[1], s[0]] : s;
  }
  function expand(name, p, ctx) {
    const d = get(name);
    if (!d) return null;
    const s = d.size(p);
    const B = Builder(ctx.id, p, ctx, s[0], s[1]);
    d.build(B, p);
    return B.out;
  }
  function list() {
    return [...DEFS.values()].map((d) => ({ name: d.name, aliases: d.aliases || [], group: d.group, desc: d.desc, options: Object.fromEntries(Object.entries(d.options || {}).map(([k, v]) => [k, { default: v[0], what: v[1] }])), free: !!d.free }));
  }
  const api = { get, size, expand, list, names: () => [...DEFS.keys()], turnDir };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.MSTemplates = api;
})(typeof window !== 'undefined' ? window : this);
