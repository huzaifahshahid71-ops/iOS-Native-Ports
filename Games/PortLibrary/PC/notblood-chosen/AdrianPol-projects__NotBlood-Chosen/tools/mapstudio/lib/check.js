// Map Studio checker: what a player would run into. Uses Caleb's real size and how high he can step and jump.
//
//   MSCheck.check(map, {mode, names}) -> {problems: [{level, at, message, hint}], reach: {...}, stats}
//   MSCheck.fix(map) -> {fixed: ['what was fixed', ...]}   (repairs a map in place: links, sectors of sprites, ...)
//
// "names" (optional) maps a sector number to a room name, so messages can say "room hall" instead of "sector 12".
(function (root) {
  'use strict';
  const NODE = typeof module !== 'undefined' && module.exports;
  const V = NODE ? require('./validate.js') : root.MSValidate;
  const B = NODE ? require('./blood.js') : root.MSBlood;
  const TI = NODE ? require('./tileinfo.js') : root.MSTileInfo;
  const Z = 16, P = B.PLAYER;

  const isMover = (s) => s.type === 600 || s.type === 614 || s.type === 616 || s.type === 617;

  function graph(map) {
    const S = map.sectors, W = map.walls;
    const sectorOf = new Int32Array(W.length).fill(-1);
    S.forEach((s, si) => { for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) sectorOf[k] = si; });
    // floor heights a sector can have (a lift has two), and its ceiling with any door open (z grows down)
    const floors = S.map((s) => {
      const x = s.ext;
      if (isMover(s) && x && x.onFloorZ !== x.offFloorZ) return [x.offFloorZ, x.onFloorZ];
      return [s.floorz];
    });
    const ceil = S.map((s) => {
      if (s.ceilingstat & 1) return -Infinity;
      const x = s.ext;
      if (isMover(s) && x) return Math.min(x.onCeilZ, x.offCeilZ, s.ceilingz);
      return s.ceilingz;
    });
    // the openings between sectors: runs of walls in one loop with the same sector behind
    const openings = [];
    S.forEach((s, si) => {
      const loops = V.loopsOf(map, si);
      if (!loops) return;
      for (const l of loops) {
        // start the walk after a change, so runs don't wrap
        let start = 0;
        for (let i = 0; i < l.length; i++) if (W[l[i]].nextsector !== W[l[(i + l.length - 1) % l.length]].nextsector) { start = i; break; }
        let run = null;
        for (let j = 0; j < l.length; j++) {
          const k = l[(start + j) % l.length], w = W[k];
          if (w.nextsector < 0) { run = null; continue; }
          if (!run || run.to !== w.nextsector) { run = { from: si, to: w.nextsector, walls: [], len: 0 }; openings.push(run); }
          const w2 = W[w.point2];
          run.walls.push(k);
          run.len += Math.hypot(w2.x - w.x, w2.y - w.y);
        }
      }
    });
    return { sectorOf, floors, ceil, openings };
  }

  function wallMid(map, k) { const w = map.walls[k], w2 = map.walls[w.point2]; return [(w.x + w2.x) / 2, (w.y + w2.y) / 2]; }

  // without a script we don't know which sectors are windows: a low, thin sector between two others is one
  function guessWindows(map, g) {
    const out = new Set();
    map.sectors.forEach((s, si) => {
      if (s.ceilingstat & 1 || isMover(s)) return;
      const room = (Math.min(...g.floors[si]) - g.ceil[si]) / Z;
      const xs = [], ys = [], nb = new Set();
      for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) { const w = map.walls[k]; xs.push(w.x); ys.push(w.y); if (w.nextsector >= 0) nb.add(w.nextsector); }
      const thin = Math.min(Math.max(...xs) - Math.min(...xs), Math.max(...ys) - Math.min(...ys));
      const sill = [...nb].every((n) => (Math.min(...g.floors[n]) - Math.max(...g.floors[si])) / Z > P.stepMax);
      if (thin <= 512 && nb.size >= 2 && (room < P.height || sill)) out.add(si);
    });
    return out;
  }

  // Standing decorations should touch the ground. Where Build draws a sprite's picture: its z is the foot, or
  // the middle with cstat 128, moved up by the tile's y offset (picanm) and the sprite's own. Hanging things
  // (chandeliers, lamps, glows, smoke, cobwebs...) are left alone.
  const STANDING = new Set(B.THINGS.filter((t) => t.decor && t.face === 'face' && !/chandelier|lamp|lantern|hanging|glow|smoke|cobweb|chains|crucified/.test(t.name)).map((t) => t.tile));
  function pictureBottom(s) {
    const t = TI.info(s.picnum);
    if (!t) return null;
    const yo = (t.yofs + ((s.yoffset << 24) >> 24)) * s.yrepeat * 4;
    return s.cstat & 128 ? s.z + t.h * s.yrepeat * 2 - yo : s.z - yo;
  }
  function floating(map) {
    const out = [];
    map.sprites.forEach((s, i) => {
      if (s.statnum !== 0 || s.type !== 0 || (s.cstat & (48 | 32768)) || !STANDING.has(s.picnum) || !map.sectors[s.sectnum]) return;
      const bottom = pictureBottom(s);
      if (bottom === null) return;
      const gap = V.slopeZ(map, s.sectnum, s.x, s.y, 'floor') - bottom;
      if (gap > 32 * 16) out.push({ i, gap });
    });
    return out;
  }

  function check(map, opts) {
    opts = opts || {};
    const S = map.sectors, W = map.walls, SP = map.sprites;
    const problems = [];
    const say = (level, at, message, hint) => { const p = { level, at, message }; if (hint) p.hint = hint; problems.push(p); };
    const nameOf = (si) => (opts.names && opts.names[si] ? opts.names[si] : `sector ${si}`);
    for (const p of V.structure(map, opts)) problems.push(p);
    if (problems.some((p) => p.level === 'error' && /loops|out of range|point back|same line/.test(p.message))) return { problems, reach: null };
    const g = graph(map);

    // ---- rooms people can't stand in ------------------------------------------------------------
    const skip = opts.skip || guessWindows(map, g);
    S.forEach((s, si) => {
      if (s.ceilingstat & 1 || skip.has(si)) return;
      const room = (Math.min(...g.floors[si]) - g.ceil[si]) / Z;
      if (isMover(s)) return;
      if (room <= 0) return;
      if (room < P.crouchHeight) say('warning', nameOf(si), `only ${Math.round(room)} units from floor to ceiling: too low even to crawl through (Caleb needs ${P.crouchHeight})`);
      else if (room < P.height) say('warning', nameOf(si), `only ${Math.round(room)} units from floor to ceiling: Caleb has to crouch (he is ${P.height} tall)`, 'make it at least 1280 tall');
    });
    // ---- decorations that float above the floor ------------------------------------------------------------
    const fl = floating(map);
    if (fl.length) {
      const names = fl.slice(0, 6).map((f) => { const d = B.THINGS.find((t) => t.decor && t.tile === map.sprites[f.i].picnum); return `${d ? d.name : 'tile ' + map.sprites[f.i].picnum} (sprite ${f.i}, ${Math.round(f.gap / 16)} up)`; });
      say(opts.strict ? 'warning' : 'note', 'things', `${fl.length} decoration${fl.length > 1 ? 's float' : ' floats'} above the floor: ${names.join(', ')}${fl.length > 6 ? ', ...' : ''}`, 'msmap fix puts them on the floor');
    }
    // ---- textures that don't exist ----------------------------------------------------------------
    const missing = new Set();
    const tileOk = (n) => { const t = TI.info(n); return t && t.w > 0 && t.h > 0; };
    S.forEach((s, si) => { if (!tileOk(s.floorpicnum)) missing.add(`${nameOf(si)} floor (${s.floorpicnum})`); if (!(s.ceilingstat & 1) && !tileOk(s.ceilingpicnum)) missing.add(`${nameOf(si)} ceiling (${s.ceilingpicnum})`); });
    W.forEach((w, i) => { if (!tileOk(w.picnum)) missing.add(`wall ${i} (${w.picnum})`); });
    if (missing.size) say('warning', 'textures', `${missing.size} surfaces use a picture that is empty in Blood's art: ${[...missing].slice(0, 6).join(', ')}${missing.size > 6 ? ', ...' : ''}`, 'pick a texture from the texture list (msmap textures)');

    // ---- where can Caleb go? ---------------------------------------------------------------------
    const start = SP.find((s) => s.type === 1) || SP.find((s) => s.type === 2);
    const starts = SP.filter((s) => s.type === 1 || s.type === 2);
    let reach = null;
    if (start && S[start.sectnum]) {
      reach = reachability(map, g, start, opts);
      const stuck = new Set();
      // places nobody could stand in anyway (window sills, solid-looking blocks under the ceiling) aren't news
      const standable = (si) => S[si].ceilingstat & 1 || isMover(S[si]) || (Math.min(...g.floors[si]) - g.ceil[si]) / Z >= P.crouchHeight;
      // a block too high to climb with nothing on it is a wall, not a missed room (hedges, tall crates)
      const hasStuff = new Set(SP.filter((s) => s.type === 1 || s.type === 2 || (s.type >= 40 && s.type <= 145)).map((s) => s.sectnum));
      const isBlock = (si) => {
        if (hasStuff.has(si)) return false;
        const near = g.openings.filter((o) => o.to === si && reach.seen.has(o.from));
        return near.length > 0 && near.every((o) => (Math.max(...g.floors[o.from]) - Math.min(...g.floors[si])) / Z > P.jumpMax);
      };
      S.forEach((s, si) => { if (!reach.seen.has(si) && !skip.has(si) && standable(si) && !isBlock(si)) stuck.add(si); });
      // group the unreachable sectors by room name
      const byName = new Map();
      for (const si of stuck) { const n = nameOf(si); if (!byName.has(n)) byName.set(n, []); byName.get(n).push(si); }
      // a room behind a locked door says which door: the reason sits on the door's own sector
      const whyOf = (list) => {
        for (const si of list) if (reach.blocked.get(si)) return reach.blocked.get(si);
        for (const si of list) for (const o of g.openings) if (o.to === si && stuck.has(o.from) && reach.blocked.get(o.from)) return `it is behind ${nameOf(o.from)}, and ${reach.blocked.get(o.from).replace(/^the way in /, '')}`;
        return null;
      };
      for (const [n, list] of byName) {
        const why = whyOf(list);
        say('warning', n, `Caleb can't get here from the start${why ? ': ' + why : ''}`, why && /key/.test(why) ? 'put the key somewhere Caleb can reach first' : 'add a door, stairs, a ramp or a lift');
      }
      // things that can't be reached
      const lost = [];
      SP.forEach((s, i) => { if ((s.type >= 40 && s.type <= 145) && !reach.seen.has(s.sectnum)) lost.push(`${(B.thing(s.type) || { name: 'type ' + s.type }).name} (sprite ${i})`); });
      if (lost.length) say('warning', 'things', `${lost.length} pickups are where Caleb can't get: ${lost.slice(0, 6).join(', ')}${lost.length > 6 ? ', ...' : ''}`);
      for (const s of starts) if (!reach.seen.has(s.sectnum)) say(opts.strict ? 'error' : 'warning', nameOf(s.sectnum), `a ${s.type === 1 ? 'player' : 'bloodbath'} start is in a place the other starts can't reach`);
      // places you can fall into and not leave
      const back = reachability(map, g, start, Object.assign({}, opts, { reverse: true, keys: reach.keys, channels: reach.channels }));
      const traps = new Map();
      for (const si of reach.seen) if (!back.seen.has(si)) { const n = nameOf(si); if (!traps.has(n)) traps.set(n, si); }
      for (const [n, si] of traps) if (!skip.has(si)) say('warning', n, "Caleb can get in here but can't get back out", 'add stairs, a lift or a teleporter out (fine for a pit of death, but say so)');
      for (const t of reach.tight) say('note', t.at, t.message);
    } else say('error', 'map', 'there is no player start, so nothing can be checked for reaching');

    // ---- bloodbath -------------------------------------------------------------------------------
    if (opts.mode === 'bloodbath') {
      const bb = SP.filter((s) => s.type === 2);
      for (let i = 0; i < bb.length; i++) for (let j = i + 1; j < bb.length; j++) {
        const d = Math.hypot(bb[i].x - bb[j].x, bb[i].y - bb[j].y);
        if (d < 768) say('warning', `bloodbath starts ${i} and ${j}`, `are only ${Math.round(d)} apart: players would spawn on top of each other`);
      }
      const weapons = SP.filter((s) => s.type >= 41 && s.type <= 50).length;
      if (weapons < 3) say('warning', 'things', `only ${weapons} weapons: bloodbath maps usually have every weapon`, 'use the "weapons" template');
      if (!SP.some((s) => s.type >= 107 && s.type <= 111)) say('warning', 'things', 'no health pickups', 'add life essence or doctors bags');
    }
    const stats = {
      sectors: S.length, walls: W.length, sprites: SP.length, reachable: reach ? reach.seen.size : 0,
      monsters: SP.filter((s) => s.type >= 200 && s.type < 260).length, weapons: SP.filter((s) => s.type >= 40 && s.type <= 50).length,
      secrets: S.filter((s) => s.ext && s.ext.txID === 2 && s.ext.command === 64).length, keys: reach ? [...reach.keys] : [],
    };
    return { problems, reach: reach && { sectors: [...reach.seen].sort((a, b) => a - b), keys: [...reach.keys], channels: [...reach.channels] }, stats };
  }

  // where Caleb can go from a start. Doors open if he can use them (and has the key) or if something he can
  // reach sends them a message; lifts carry him between their two heights. Repeats until nothing changes,
  // because picking up a key or pressing a switch opens more of the map.
  function reachability(map, g, start, opts) {
    const S = map.sectors, W = map.walls, SP = map.sprites;
    const keys = new Set(opts.keys || []), channels = new Set(opts.channels || []);
    const blocked = new Map();
    const tight = [];
    let seen = new Set();
    const always = () => {
      for (const s of SP) if (s.ext && s.type === 700 && s.ext.txID && (s.ext.state !== s.ext.restState || s.ext.busyTime)) channels.add(s.ext.txID);
    };
    always();
    // what a reachable thing can send
    const relay = () => {
      let changed = true;
      while (changed) {
        changed = false;
        for (const s of SP) {
          const x = s.ext;
          if (!x || !x.txID) continue;
          const fires = (x.rxID && channels.has(x.rxID)) || (x.rxID === 7);
          if (fires && !channels.has(x.txID)) { channels.add(x.txID); changed = true; }
        }
      }
    };
    const canOpen = (si) => {
      const s = S[si], x = s.ext;
      if (!x) return true;
      if (x.state) return true;
      if (x.rxID && channels.has(x.rxID)) return true;
      if (x.locked) return false;
      if (x.Key && !keys.has(x.Key)) return false;
      return !!(x.Wallpush || x.Push);
    };
    const why = (si) => {
      const s = S[si], x = s.ext || {};
      if (x.Key && !keys.has(x.Key)) return `the way in needs the ${Object.keys(B.KEYS).find((k) => B.KEYS[k] === x.Key)} key`;
      if (x.locked) return 'the door is locked';
      if (x.rxID) return `the door only opens from channel ${x.rxID}, and nothing Caleb can reach sends on it`;
      return 'no door anyone can open';
    };
    for (let round = 0; round < 50; round++) {
      relay();
      seen = new Set();
      // nodes: sector * 2 + which floor (0 or 1)
      const q = [];
      const push = (si, f) => { const k = si * 2 + f; if (!seen.has(k)) { seen.add(k); q.push(k); } };
      if (!opts.reverse) push(start.sectnum, 0);
      else {
        // walking backwards: which places can reach the start
        push(start.sectnum, 0);
        if (g.floors[start.sectnum].length > 1) push(start.sectnum, 1);
      }
      const passable = (si) => !isMover(S[si]) || g.floors[si].length > 1 || canOpen(si);
      while (q.length) {
        const k = q.shift(), si = k >> 1, f = k & 1;
        // ride a lift
        if (g.floors[si].length > 1 && canOpen(si)) push(si, 1 - f);
        // teleporters
        if (S[si].type === 604 && S[si].ext && S[si].ext.marker0 >= 0 && SP[S[si].ext.marker0] && !opts.reverse) push(SP[S[si].ext.marker0].sectnum, 0);
        if (opts.reverse) for (let t = 0; t < S.length; t++) if (S[t].type === 604 && S[t].ext && SP[S[t].ext.marker0] && SP[S[t].ext.marker0].sectnum === si) for (let ff = 0; ff < g.floors[t].length; ff++) push(t, ff);
        for (const o of g.openings) {
          if ((opts.reverse ? o.to : o.from) !== si) continue;
          const other = opts.reverse ? o.from : o.to;
          if (!passable(other)) { if (!blocked.has(other)) blocked.set(other, why(other)); continue; }
          if (o.walls.every((w) => W[w].cstat & 1 || (W[o.walls[0]].nextwall >= 0 && W[W[w].nextwall].cstat & 1))) continue;
          if (o.len < P.radius * 2) continue;
          const mid = wallMid(map, o.walls[Math.floor(o.walls.length / 2)]);
          for (let ff = 0; ff < g.floors[other].length; ff++) {
            // floors at the opening (slopes count)
            const fromS = opts.reverse ? other : si, toS = opts.reverse ? si : other;
            const fromF = opts.reverse ? ff : f, toF = opts.reverse ? f : ff;
            const fz = g.floors[fromS].length > 1 ? g.floors[fromS][fromF] : V.slopeZ(map, fromS, mid[0], mid[1], 'floor');
            const tz = g.floors[toS].length > 1 ? g.floors[toS][toF] : V.slopeZ(map, toS, mid[0], mid[1], 'floor');
            const top = Math.max(g.ceil[fromS], g.ceil[toS]);
            const room = (Math.max(fz, tz) - top) / Z;
            if (room < P.crouchHeight) continue;
            const up = (fz - tz) / Z;
            if (up > P.jumpMax) continue;
            if (opts.reverse) push(other, ff); else push(other, ff);
            if (!opts.reverse && up > P.jump && up <= P.jumpMax && g.floors[toS].length === 1 && g.floors[fromS].length === 1) tight.push({ at: `${opts.names && opts.names[toS] ? opts.names[toS] : 'sector ' + toS}`, message: `getting up here from ${opts.names && opts.names[fromS] ? opts.names[fromS] : 'sector ' + fromS} takes a hard jump (${Math.round(up)} up)` });
            if (!opts.reverse && o.len < P.minWidth) tight.push({ at: `${opts.names && opts.names[toS] ? opts.names[toS] : 'sector ' + toS}`, message: `the way in from ${opts.names && opts.names[fromS] ? opts.names[fromS] : 'sector ' + fromS} is only ${Math.round(o.len)} wide (Caleb is ${P.radius * 2})` });
          }
        }
      }
      // keys and switches in reach
      const sectors = new Set([...seen].map((k) => k >> 1));
      let more = false;
      for (const s of SP) {
        if (!sectors.has(s.sectnum)) continue;
        if (s.type >= 100 && s.type <= 106 && !keys.has(s.type - 99)) { keys.add(s.type - 99); more = true; }
        const x = s.ext;
        if (x && x.txID && !channels.has(x.txID) && (x.Push || x.Pickup || x.Impact || x.Touch || x.Sight || x.Proximity || (s.type >= 200 && s.type < 260) || s.type === 20 || s.type === 21)) { channels.add(x.txID); more = true; }
      }
      for (const si of sectors) { const x = S[si].ext; if (x && x.txID && (x.Enter || x.Exit || x.Push || x.Wallpush) && !channels.has(x.txID)) { channels.add(x.txID); more = true; } }
      for (let i = 0; i < W.length; i++) { const x = W[i].ext; if (x && x.txID && x.triggerPush && sectors.has(g.sectorOf[i]) && !channels.has(x.txID)) { channels.add(x.txID); more = true; } }
      if (!more) { seen = sectors; break; }
    }
    if (!(seen instanceof Set) || [...seen].some((v) => v > S.length)) seen = new Set([...seen].map((k) => k >> 1));
    const uniq = new Map();
    for (const t of tight) uniq.set(t.at + t.message, t);
    return { seen, keys, channels, blocked, tight: [...uniq.values()] };
  }

  // ---- repairs, like an editor does when it loads a damaged map --------------------------------------
  function fix(map) {
    const S = map.sectors, W = map.walls, SP = map.sprites, fixed = [];
    const g = { sectorOf: new Int32Array(W.length).fill(-1) };
    S.forEach((s, si) => { for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) g.sectorOf[k] = si; });
    // joined walls: find the wall with the same two corners the other way round
    const key = (a, b) => `${a.x},${a.y},${b.x},${b.y}`;
    const byLine = new Map();
    W.forEach((w, i) => byLine.set(key(w, W[w.point2] || w), i));
    let relinked = 0;
    W.forEach((w, i) => {
      const w2 = W[w.point2];
      if (!w2) return;
      const j = byLine.get(key(w2, w));
      const want = j !== undefined && j !== i ? j : -1;
      const wantS = want >= 0 ? g.sectorOf[want] : -1;
      if (w.nextwall !== want || w.nextsector !== wantS) { w.nextwall = want; w.nextsector = wantS; relinked++; }
    });
    if (relinked) fixed.push(`${relinked} walls joined to the right wall on the other side`);
    // sprites in the right sector, not under the floor
    let moved = 0, lifted = 0;
    SP.forEach((s) => {
      if (s.statnum >= 1024) return;
      if (!S[s.sectnum] || !V.inSector(map, s.sectnum, s.x, s.y)) {
        for (let si = 0; si < S.length; si++) if (V.inSector(map, si, s.x, s.y)) { s.sectnum = si; moved++; break; }
      }
      if (!S[s.sectnum]) return;
      const f = V.slopeZ(map, s.sectnum, s.x, s.y, 'floor');
      if (s.z > f && !(s.cstat & 32768)) { s.z = Math.round(f); lifted++; }
    });
    if (moved) fixed.push(`${moved} sprites put in the sector they stand in`);
    // monsters need an x-sprite (the game asserts it)
    let xs = 0;
    SP.forEach((s) => { if (s.statnum === 6 && !s.ext) { s.ext = {}; xs++; } });
    if (xs) fixed.push(`${xs} monsters given the x-sprite the game needs`);
    if (lifted) fixed.push(`${lifted} sprites lifted out of the floor`);
    // standing decorations dropped onto the floor
    const fl = floating(map);
    for (const f of fl) map.sprites[f.i].z = Math.round(map.sprites[f.i].z + f.gap);
    if (fl.length) fixed.push(`${fl.length} floating decorations put on the floor`);
    // x-structures point back at their owner
    let refs = 0;
    for (const list of [S, W, SP]) list.forEach((o, i) => { if (o.ext && o.ext.reference !== i) { o.ext.reference = i; refs++; } });
    if (refs) fixed.push(`${refs} extra-data references corrected`);
    // the secret count
    const secrets = S.filter((s) => s.ext && s.ext.txID === 2 && s.ext.command === 64).length;
    const counter = SP.find((s) => s.ext && s.ext.rxID === 7 && s.ext.txID === 1);
    if (secrets && counter && counter.ext.command !== 64 + secrets) { counter.ext.command = 64 + secrets; fixed.push(`the secret count set to ${secrets}`); }
    // a closed door or lift sitting away from where it starts
    S.forEach((s, si) => {
      const x = s.ext;
      if (!isMover(s) || !x) return;
      const st = x.state ? 'on' : 'off';
      if (x[st + 'CeilZ'] !== s.ceilingz || x[st + 'FloorZ'] !== s.floorz) {
        if (x.onCeilZ === 0 && x.offCeilZ === 0 && x.onFloorZ === 0 && x.offFloorZ === 0) { x.onCeilZ = x.offCeilZ = s.ceilingz; x.onFloorZ = x.offFloorZ = s.floorz; }
        else { s.ceilingz = x[st + 'CeilZ']; s.floorz = x[st + 'FloorZ']; }
        fixed.push(`sector ${si} moved to its ${st} position`);
      }
    });
    if (map.header && S.length) {
      const st = SP.find((s) => s.type === 1);
      if (st && (map.header.startX !== st.x || map.header.startY !== st.y || map.header.startSector !== st.sectnum)) {
        Object.assign(map.header, { startX: st.x, startY: st.y, startZ: st.z, startAng: st.ang, startSector: st.sectnum });
        fixed.push('the map start moved to the player start');
      }
    }
    return { fixed };
  }

  function text(res) {
    const order = { error: 0, warning: 1, note: 2 };
    return res.problems.slice().sort((a, b) => order[a.level] - order[b.level])
      .map((p) => `${p.level.toUpperCase()}${p.at ? ' [' + p.at + ']' : ''}: ${p.message}${p.hint ? '\n    fix: ' + p.hint : ''}`).join('\n');
  }

  const api = { check, fix, text, graph };
  if (NODE) module.exports = api;
  else root.MSCheck = api;
})(typeof window !== 'undefined' ? window : this);
