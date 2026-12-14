// Map Studio: is a Blood map well formed? Works on any map (rooms with holes, several loops), from the
// compiler or read from a .MAP file. Every problem says where it is, in plain words.
//
//   MSValidate.structure(map) -> [{level: 'error'|'warning', at: 'sector 12', message}]
(function (root) {
  'use strict';
  const LIMITS = { sectors: 4096, walls: 16384, sprites: 16384, tiles: 30720 };
  const ORIGINAL = { sectors: 1024, walls: 8192, sprites: 4096 };

  function area2(loop) {
    let a = 0;
    for (let i = 0; i < loop.length; i++) { const p = loop[i], q = loop[(i + 1) % loop.length]; a += p[0] * q[1] - q[0] * p[1]; }
    return a;
  }
  function pointInPoly(x, y, loop) {
    let c = false;
    for (let i = 0, j = loop.length - 1; i < loop.length; j = i++) {
      const [x1, y1] = loop[i], [x2, y2] = loop[j];
      if ((y1 > y) !== (y2 > y) && x < x1 + (y - y1) * (x2 - x1) / (y2 - y1)) c = !c;
    }
    return c;
  }
  // the loops of a sector, as lists of wall indices; null if the walls don't make loops
  function loopsOf(map, si) {
    const s = map.sectors[si], out = [], seen = new Set();
    for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) {
      if (seen.has(k)) continue;
      const loop = [];
      let i = k;
      while (!seen.has(i)) {
        if (i < s.wallptr || i >= s.wallptr + s.wallnum) return null;
        seen.add(i); loop.push(i);
        i = map.walls[i].point2;
      }
      if (i !== k) return null;
      out.push(loop);
    }
    return out;
  }
  function inSector(map, si, x, y) {
    const loops = loopsOf(map, si);
    if (!loops) return false;
    let c = false;
    for (const l of loops) if (pointInPoly(x, y, l.map((i) => [map.walls[i].x, map.walls[i].y]))) c = !c;
    return c;
  }
  function slopeZ(map, si, x, y, which) {
    const s = map.sectors[si], z = s[which + 'z'];
    if (!(s[which + 'stat'] & 2) || !s[which + 'heinum']) return z;
    const w = map.walls[s.wallptr], w2 = map.walls[w.point2];
    const dx = w2.x - w.x, dy = w2.y - w.y, len = Math.hypot(dx, dy);
    if (!len) return z;
    return z + s[which + 'heinum'] * ((dx * (y - w.y) - dy * (x - w.x)) / len) / 256;
  }

  function structure(map, opts) {
    opts = opts || {};
    const out = [];
    const P = (level, at, message, hint) => { const o = { level, at, message }; if (hint) o.hint = hint; out.push(o); };
    // faults the game puts up with (Blood's own maps have them): errors for maps Map Studio builds (strict),
    // warnings for any other map
    const SOFT = opts.strict ? 'error' : 'warning';
    const S = map.sectors, W = map.walls, SP = map.sprites;
    if (!S.length) { P('error', 'map', 'the map has no sectors'); return out; }
    for (const k of ['sectors', 'walls', 'sprites']) {
      if (map[k].length > LIMITS[k]) P('error', 'map', `${map[k].length} ${k}; Blood allows ${LIMITS[k]}`);
      else if (map[k].length > ORIGINAL[k]) P('warning', 'map', `${map[k].length} ${k}; the original Blood allows ${ORIGINAL[k]}, NotBlood ${LIMITS[k]}`);
    }
    const owner = new Int32Array(W.length).fill(-1);
    S.forEach((s, si) => {
      const at = `sector ${si}`;
      if (s.wallptr < 0 || s.wallnum < 3 || s.wallptr + s.wallnum > W.length) { P('error', at, 'its walls are out of range'); return; }
      for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) {
        if (owner[k] >= 0) P('error', at, `wall ${k} also belongs to sector ${owner[k]}`);
        owner[k] = si;
      }
      const loops = loopsOf(map, si);
      if (!loops) { P('error', at, "its walls don't join up into closed loops"); return; }
      const pts = loops.map((l) => l.map((i) => [W[i].x, W[i].y]));
      // the outline is the biggest loop (Build doesn't need it first; Map Studio writes it first); it goes
      // clockwise and the holes the other way, so the sector is on the right of every wall
      let outer = 0;
      pts.forEach((q, k) => { if (Math.abs(area2(q)) > Math.abs(area2(pts[outer]))) outer = k; });
      if (area2(pts[outer]) <= 0) P(SOFT, at, `its outline (loop ${outer + 1} of its walls) must go clockwise`);
      for (let k = 0; k < pts.length; k++) {
        if (k === outer) continue;
        if (area2(pts[k]) >= 0) P(SOFT, at, `loop ${k + 1} of its walls is a hole, so it must go counter-clockwise`);
        const p = pts[k][0], q = pts[k][1];
        const mid = [(p[0] + q[0]) / 2, (p[1] + q[1]) / 2];
        if (!pointInPoly(mid[0], mid[1], pts[outer])) P(SOFT, at, `hole ${k + 1} is not inside the sector's outline`);
      }
      for (const l of loops) for (const i of l) {
        const w = W[i], w2 = W[w.point2];
        if (w.x === w2.x && w.y === w2.y) P('error', `wall ${i}`, 'has no length (two corners at the same place)');
      }
      // floor below the ceiling at every corner
      const door = s.type === 600 || (s.ext && s.ext.onCeilZ !== undefined && s.ext.onCeilZ !== s.ext.offCeilZ);
      let worst = Infinity;
      for (const l of loops) for (const i of l) worst = Math.min(worst, slopeZ(map, si, W[i].x, W[i].y, 'floor') - slopeZ(map, si, W[i].x, W[i].y, 'ceiling'));
      if (worst < 0 && !door) P(SOFT, at, `its floor goes above its ceiling (by ${Math.round(-worst / 16)} units)`);
      else if (worst === 0 && !door && !(s.ceilingstat & 1)) P('warning', at, 'its floor touches its ceiling, so nobody can go in');
      if (s.ceilingpicnum < 0 || s.ceilingpicnum >= LIMITS.tiles || s.floorpicnum < 0 || s.floorpicnum >= LIMITS.tiles) P('error', at, 'a picture number is out of range');
      if (s.type === 600 || s.type === 614) {
        const x = s.ext;
        if (!x) P(SOFT, at, 'a moving sector without its extra data');
        else {
          const st = x.state ? 'on' : 'off';
          // the game moves it there when the level starts (trInit); worth knowing, not a fault
          if (x[st + 'CeilZ'] !== s.ceilingz || x[st + 'FloorZ'] !== s.floorz) P('note', at, `it is drawn away from its ${st} position; the game moves it there when the level starts`);
          if (!x.busyTimeA && !x.busyTimeB) P('warning', at, 'it moves in no time (busy time 0)');
          if (x.onCeilZ > x.onFloorZ || x.offCeilZ > x.offFloorZ) P(SOFT, at, 'when it moves its floor ends above its ceiling');
        }
      }
    });
    W.forEach((w, i) => {
      const at = `wall ${i}`;
      if (w.point2 < 0 || w.point2 >= W.length) { P('error', at, 'point2 is out of range'); return; }
      if (w.picnum < 0 || w.picnum >= LIMITS.tiles || w.overpicnum < 0 || w.overpicnum >= LIMITS.tiles) P('error', at, 'a picture number is out of range');
      if (w.nextwall >= 0) {
        const o = W[w.nextwall];
        if (!o) { P('error', at, 'nextwall is out of range'); return; }
        if (o.nextwall !== i) P(SOFT, at, `its other side (wall ${w.nextwall}) doesn't point back`);
        if (o.x !== W[w.point2].x || o.y !== W[w.point2].y || W[o.point2].x !== w.x || W[o.point2].y !== w.y) P(SOFT, at, `it and its other side (wall ${w.nextwall}) are not the same line`);
        if (owner[w.nextwall] !== w.nextsector) P(SOFT, at, `nextsector is ${w.nextsector} but its other side is in sector ${owner[w.nextwall]}`);
      } else if (w.nextsector >= 0) P(SOFT, at, 'it has a nextsector but no nextwall');
    });
    SP.forEach((s, i) => {
      const at = `sprite ${i}`;
      if (s.statnum >= 1024) return;
      if (s.sectnum < 0 || s.sectnum >= S.length) { P('error', at, 'its sector is out of range'); return; }
      if (s.picnum < 0 || s.picnum >= LIMITS.tiles) P('error', at, 'its picture number is out of range');
      if (!inSector(map, s.sectnum, s.x, s.y)) P(SOFT, at, `it is not inside its sector (${s.sectnum})`);
      const f = slopeZ(map, s.sectnum, s.x, s.y, 'floor'), c = slopeZ(map, s.sectnum, s.x, s.y, 'ceiling');
      const sec = S[s.sectnum];
      const moving = sec.ext && (sec.ext.onFloorZ !== sec.ext.offFloorZ || sec.ext.onCeilZ !== sec.ext.offCeilZ);
      if (s.z > f + 16 && !moving) P(SOFT, at, `it is ${Math.round((s.z - f) / 16)} units below the floor`);
      if (s.z < c - 16 && !(sec.ceilingstat & 1) && !moving) P('warning', at, `it is ${Math.round((c - s.z) / 16)} units above the ceiling`);
      // Blood stops the game (an assertion in actor.cpp) on a monster without an x-sprite
      if (s.statnum === 6 && !s.ext) P('error', at, `it is a monster (type ${s.type}) without an x-sprite: the game stops when the level starts`, 'msmap fix adds one');
    });
    // x-structures
    const tx = new Map(), rx = new Map();
    const note = (m, ch, what) => { if (!m.has(ch)) m.set(ch, []); m.get(ch).push(what); };
    S.forEach((s, i) => { if (s.ext) { if (s.ext.txID) note(tx, s.ext.txID, `sector ${i}`); if (s.ext.rxID) note(rx, s.ext.rxID, `sector ${i}`); } });
    W.forEach((w, i) => { if (w.ext) { if (w.ext.txID) note(tx, w.ext.txID, `wall ${i}`); if (w.ext.rxID) note(rx, w.ext.rxID, `wall ${i}`); } });
    SP.forEach((s, i) => { if (s.ext) { if (s.ext.txID) note(tx, s.ext.txID, `sprite ${i}`); if (s.ext.rxID) note(rx, s.ext.rxID, `sprite ${i}`); } });
    for (const [ch, who] of tx) if (ch >= 100 && !rx.has(ch)) P('warning', who[0], `sends on channel ${ch} but nothing listens to it`);
    for (const [ch, who] of rx) if (ch >= 100 && !tx.has(ch)) P('warning', who[0], `listens to channel ${ch} but nothing sends on it`);
    // secrets
    const secrets = S.filter((s) => s.ext && s.ext.txID === 2 && s.ext.command === 64).length + SP.filter((s) => s.ext && s.ext.txID === 2 && s.ext.command === 64 && s.type !== 0).length;
    const counters = SP.filter((s) => s.ext && s.ext.rxID === 7 && s.ext.txID === 1);
    if (secrets && !counters.length) P('warning', 'map', `the map has ${secrets} secret(s) but never tells the game how many (an invisible sprite: rxID 7, txID 1, command ${64 + secrets})`);
    for (const c of counters) if (c.ext.command !== 64 + secrets) P('warning', `sprite ${SP.indexOf(c)}`, `says the map has ${c.ext.command - 64} secrets, but it has ${secrets}`);
    // starts
    const starts = SP.filter((s) => s.type === 1), bb = SP.filter((s) => s.type === 2);
    if (!starts.length && opts.mode !== 'bloodbath') P('error', 'map', 'there is no player start (sprite type 1)');
    if (opts.mode === 'bloodbath' && bb.length < 8) P('warning', 'map', `${bb.length} bloodbath starts; a bloodbath map needs 8`);
    if (map.header && S[map.header.startSector] && !inSector(map, map.header.startSector, map.header.startX, map.header.startY)) P('warning', 'header', 'the start position is not in the start sector');
    return out;
  }

  const api = { structure, loopsOf, inSector, slopeZ, pointInPoly, area2, LIMITS };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.MSValidate = api;
})(typeof window !== 'undefined' ? window : this);
