// Map Studio geometry: turns painted outlines into Build sectors and walls.
//
// Every room, door, pillar and so on is an outline ("region") with an owner and a priority. Where
// outlines overlap, the one with the higher priority wins, like painting one shape over another.
// Regions marked solid paint solid rock. Everything is cut into a planar map, the pieces are merged
// back per owner, and each connected piece becomes one Build sector, its holes included. Walls between
// two sectors are linked (nextwall/nextsector) and split wherever the neighbour changes.
//
// Coordinates are Build units (x east, y south), whole numbers. Build wants a sector's outer loop
// clockwise on screen, which is a positive shoelace area with these numbers, and holes the other way.
(function (root) {
  'use strict';

  function area2(pts) {
    let a = 0;
    for (let i = 0; i < pts.length; i++) {
      const p = pts[i], q = pts[(i + 1) % pts.length];
      a += p[0] * q[1] - q[0] * p[1];
    }
    return a;
  }

  // even-odd crossing test; points exactly on an edge may go either way
  function pointInPoly(x, y, pts) {
    let inside = false;
    for (let i = 0, j = pts.length - 1; i < pts.length; j = i++) {
      const xi = pts[i][0], yi = pts[i][1], xj = pts[j][0], yj = pts[j][1];
      if ((yi > y) !== (yj > y) && x < (xj - xi) * (y - yi) / (yj - yi) + xi) inside = !inside;
    }
    return inside;
  }

  const orient = (ax, ay, bx, by, cx, cy) => (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);

  // p lies on segment a-b, strictly between the ends
  function strictlyOn(ax, ay, bx, by, px, py) {
    if (orient(ax, ay, bx, by, px, py) !== 0) return false;
    const dot = (px - ax) * (bx - ax) + (py - ay) * (by - ay), len2 = (bx - ax) * (bx - ax) + (by - ay) * (by - ay);
    return dot > 0 && dot < len2;
  }

  // ---- cutting all outlines into elementary edges ---------------------------------------------------
  // segs: flat [x1,y1,x2,y2] arrays. Returns deduplicated edges that only meet at their ends.
  function cutSegments(input) {
    let segs = [];
    const seen = new Set();
    const addSeg = (list, x1, y1, x2, y2) => {
      if (x1 === x2 && y1 === y2) return;
      const k = (x1 < x2 || (x1 === x2 && y1 < y2)) ? x1 + ',' + y1 + ',' + x2 + ',' + y2 : x2 + ',' + y2 + ',' + x1 + ',' + y1;
      if (seen.has(k)) return;
      seen.add(k);
      list.push([x1, y1, x2, y2]);
    };
    for (const s of input) addSeg(segs, s[0], s[1], s[2], s[3]);

    for (let round = 0; round < 5; round++) {
      const n = segs.length;
      if (!n) return segs;
      let minx = Infinity, miny = Infinity, maxx = -Infinity, maxy = -Infinity;
      for (const s of segs) {
        minx = Math.min(minx, s[0], s[2]); maxx = Math.max(maxx, s[0], s[2]);
        miny = Math.min(miny, s[1], s[3]); maxy = Math.max(maxy, s[1], s[3]);
      }
      const span = Math.max(maxx - minx, maxy - miny, 1);
      const cell = Math.max(64, Math.min(4096, Math.ceil(span / Math.sqrt(n) * 2)));
      const grid = new Map();
      segs.forEach((s, i) => {
        const cx0 = Math.floor((Math.min(s[0], s[2]) - minx) / cell), cx1 = Math.floor((Math.max(s[0], s[2]) - minx) / cell);
        const cy0 = Math.floor((Math.min(s[1], s[3]) - miny) / cell), cy1 = Math.floor((Math.max(s[1], s[3]) - miny) / cell);
        for (let cx = cx0; cx <= cx1; cx++) for (let cy = cy0; cy <= cy1; cy++) {
          const k = cx * 1048576 + cy;
          let l = grid.get(k);
          if (!l) grid.set(k, (l = []));
          l.push(i);
        }
      });
      const splits = segs.map(() => []);
      const tested = new Set();
      let rounded = false;
      for (const list of grid.values()) {
        for (let a = 0; a < list.length; a++) for (let b = a + 1; b < list.length; b++) {
          const i = Math.min(list[a], list[b]), j = Math.max(list[a], list[b]);
          const pk = i * n + j;
          if (tested.has(pk)) continue;
          tested.add(pk);
          const s = segs[i], t = segs[j];
          if (Math.max(s[0], s[2]) < Math.min(t[0], t[2]) || Math.max(t[0], t[2]) < Math.min(s[0], s[2]) ||
              Math.max(s[1], s[3]) < Math.min(t[1], t[3]) || Math.max(t[1], t[3]) < Math.min(s[1], s[3])) continue;
          const d1 = orient(t[0], t[1], t[2], t[3], s[0], s[1]), d2 = orient(t[0], t[1], t[2], t[3], s[2], s[3]);
          const d3 = orient(s[0], s[1], s[2], s[3], t[0], t[1]), d4 = orient(s[0], s[1], s[2], s[3], t[2], t[3]);
          if (((d1 > 0 && d2 < 0) || (d1 < 0 && d2 > 0)) && ((d3 > 0 && d4 < 0) || (d3 < 0 && d4 > 0))) {
            const f = d1 / (d1 - d2);
            const fx = s[0] + f * (s[2] - s[0]), fy = s[1] + f * (s[3] - s[1]);
            const x = Math.round(fx), y = Math.round(fy);
            if (x !== fx || y !== fy) rounded = true;
            splits[i].push([x, y]); splits[j].push([x, y]);
            continue;
          }
          if (strictlyOn(t[0], t[1], t[2], t[3], s[0], s[1])) splits[j].push([s[0], s[1]]);
          if (strictlyOn(t[0], t[1], t[2], t[3], s[2], s[3])) splits[j].push([s[2], s[3]]);
          if (strictlyOn(s[0], s[1], s[2], s[3], t[0], t[1])) splits[i].push([t[0], t[1]]);
          if (strictlyOn(s[0], s[1], s[2], s[3], t[2], t[3])) splits[i].push([t[2], t[3]]);
        }
      }
      let changed = false;
      const out = [];
      seen.clear();
      segs.forEach((s, i) => {
        const sp = splits[i];
        if (!sp.length) { addSeg(out, s[0], s[1], s[2], s[3]); return; }
        changed = true;
        const dx = s[2] - s[0], dy = s[3] - s[1];
        const pts = sp.concat([[s[0], s[1]], [s[2], s[3]]]);
        pts.sort((p, q) => ((p[0] - s[0]) * dx + (p[1] - s[1]) * dy) - ((q[0] - s[0]) * dx + (q[1] - s[1]) * dy));
        for (let k = 0; k + 1 < pts.length; k++) addSeg(out, pts[k][0], pts[k][1], pts[k + 1][0], pts[k + 1][1]);
      });
      segs = out;
      if (!changed || !rounded) break; // rounded crossings may make new ones: look again
    }
    return segs;
  }

  // ---- faces of a planar graph ------------------------------------------------------------------------
  // edges: [{a: vertex, b: vertex, ...}], vx/vy: vertex coordinates. Half-edge 2e goes a->b, 2e+1 b->a.
  // Faces are traced with the face on the left of each half-edge: bounded faces come out with a positive
  // area, holes and the outside with a negative one.
  function traceFaces(nv, vx, vy, edges) {
    const nh = edges.length * 2;
    const from = new Int32Array(nh), to = new Int32Array(nh);
    edges.forEach((e, i) => { from[2 * i] = e.a; to[2 * i] = e.b; from[2 * i + 1] = e.b; to[2 * i + 1] = e.a; });
    const out = Array.from({ length: nv }, () => []);
    const ang = new Float64Array(nh);
    for (let h = 0; h < nh; h++) { ang[h] = Math.atan2(vy[to[h]] - vy[from[h]], vx[to[h]] - vx[from[h]]); out[from[h]].push(h); }
    const pos = new Int32Array(nh);
    for (const l of out) { l.sort((p, q) => ang[p] - ang[q]); l.forEach((h, i) => { pos[h] = i; }); }
    const next = new Int32Array(nh);
    for (let h = 0; h < nh; h++) {
      const l = out[to[h]], t = h ^ 1;
      next[h] = l[(pos[t] - 1 + l.length) % l.length];
    }
    const faceOf = new Int32Array(nh).fill(-1), faces = [];
    for (let h = 0; h < nh; h++) {
      if (faceOf[h] >= 0) continue;
      const cyc = [];
      let g = h, guard = 0;
      while (faceOf[g] < 0 && guard++ <= nh) { faceOf[g] = faces.length; cyc.push(g); g = next[g]; }
      let a = 0;
      for (const k of cyc) a += vx[from[k]] * vy[to[k]] - vx[to[k]] * vy[from[k]];
      faces.push({ halfs: cyc, area2: a });
    }
    return { from, to, faces, faceOf };
  }

  // a point just left of the face's longest half-edge: inside the face
  function samplePoint(f, from, to, vx, vy) {
    let best = f.halfs[0], bl = -1;
    for (const h of f.halfs) {
      const l = Math.hypot(vx[to[h]] - vx[from[h]], vy[to[h]] - vy[from[h]]);
      if (l > bl) { bl = l; best = h; }
    }
    const ax = vx[from[best]], ay = vy[from[best]], bx = vx[to[best]], by = vy[to[best]];
    const dx = (bx - ax) / bl, dy = (by - ay) / bl, eps = Math.min(0.05, bl / 4);
    return [(ax + bx) / 2 - dy * eps, (ay + by) / 2 + dx * eps];
  }

  // ---- the region index ------------------------------------------------------------------------------
  function RegionIndex(regions) {
    const cell = 2048, grid = new Map();
    regions.forEach((r, i) => {
      let x0 = Infinity, y0 = Infinity, x1 = -Infinity, y1 = -Infinity;
      for (const p of r.poly) { x0 = Math.min(x0, p[0]); y0 = Math.min(y0, p[1]); x1 = Math.max(x1, p[0]); y1 = Math.max(y1, p[1]); }
      r._box = [x0, y0, x1, y1];
      for (let cx = Math.floor(x0 / cell); cx <= Math.floor(x1 / cell); cx++) {
        for (let cy = Math.floor(y0 / cell); cy <= Math.floor(y1 / cell); cy++) {
          const k = cx + ',' + cy;
          let l = grid.get(k);
          if (!l) grid.set(k, (l = []));
          l.push(i);
        }
      }
    });
    // the region painted on top at this point, or -1
    this.at = (x, y) => {
      const l = grid.get(Math.floor(x / cell) + ',' + Math.floor(y / cell));
      if (!l) return -1;
      let best = -1;
      for (const i of l) {
        const r = regions[i], b = r._box;
        if (x < b[0] || x > b[2] || y < b[1] || y > b[3]) continue;
        if (best >= 0 && (regions[best].prio > r.prio || (regions[best].prio === r.prio && best > i))) continue;
        if (pointInPoly(x, y, r.poly)) best = i;
      }
      return best;
    };
  }

  // ---- the whole job --------------------------------------------------------------------------------
  // regions: [{ poly: [[x,y],...], owner: any key, prio: number, solid: bool }]
  // Returns { sectors: [{owner, wallptr, wallnum, area}], walls: [{x, y, point2, nextwall, nextsector,
  //   sector, owner, other}], notes: [] } where wall.other is the owner on the far side (null for rock).
  function buildSectors(regions, opts) {
    opts = opts || {};
    const notes = [];
    const segs = [];
    regions.forEach((r) => {
      const p = r.poly;
      for (let i = 0; i < p.length; i++) {
        const a = p[i], b = p[(i + 1) % p.length];
        segs.push([Math.round(a[0]), Math.round(a[1]), Math.round(b[0]), Math.round(b[1])]);
      }
    });
    const cut = cutSegments(segs);
    const vid = new Map(), vx = [], vy = [];
    const V = (x, y) => {
      const k = x + ',' + y;
      let i = vid.get(k);
      if (i === undefined) { i = vx.length; vid.set(k, i); vx.push(x); vy.push(y); }
      return i;
    };
    let edges = cut.map((s) => ({ a: V(s[0], s[1]), b: V(s[2], s[3]) }));
    const t1 = traceFaces(vx.length, vx, vy, edges);

    // who owns each face
    const index = new RegionIndex(regions);
    const ownerOfRegion = (ri) => (ri < 0 ? null : regions[ri].owner);
    const solidRegion = (ri) => ri < 0 || !!regions[ri].solid;
    const faceRegion = t1.faces.map((f) => { const p = samplePoint(f, t1.from, t1.to, vx, vy); return index.at(p[0], p[1]); });

    // keep the edges that separate two owners, one side being open space
    let kept = [];
    edges.forEach((e, i) => {
      const rl = faceRegion[t1.faceOf[2 * i]], rr = faceRegion[t1.faceOf[2 * i + 1]];
      const ol = ownerOfRegion(rl), or = ownerOfRegion(rr);
      const sl = solidRegion(rl), sr = solidRegion(rr);
      if (sl && sr) return;
      if (!sl && !sr && ol === or) return;
      kept.push({ a: e.a, b: e.b, left: sl ? null : ol, right: sr ? null : or, rl, rr });
    });

    // drop corners in the middle of a straight wall that nothing else touches
    if (opts.simplify !== false) {
      const adj = Array.from({ length: vx.length }, () => []);
      kept.forEach((e, i) => { adj[e.a].push(i); adj[e.b].push(i); });
      const alive = kept.map(() => true);
      for (let v = 0; v < vx.length; v++) {
        const l = adj[v].filter((i) => alive[i]);
        if (l.length !== 2) continue;
        let e1 = kept[l[0]], e2 = kept[l[1]];
        // orient e1 as (p -> v) and e2 as (v -> q)
        const flip = (e) => ({ a: e.b, b: e.a, left: e.right, right: e.left, rl: e.rr, rr: e.rl });
        if (e1.b !== v) e1 = flip(e1);
        if (e2.a !== v) e2 = flip(e2);
        const p = e1.a, q = e2.b;
        if (p === q) continue;
        if (orient(vx[p], vy[p], vx[v], vy[v], vx[q], vy[q]) !== 0) continue;
        if ((vx[v] - vx[p]) * (vx[q] - vx[v]) + (vy[v] - vy[p]) * (vy[q] - vy[v]) <= 0) continue;
        if (e1.left !== e2.left || e1.right !== e2.right || e1.rl !== e2.rl || e1.rr !== e2.rr) continue;
        alive[l[0]] = alive[l[1]] = false;
        const merged = { a: p, b: q, left: e1.left, right: e1.right, rl: e1.rl, rr: e1.rr };
        kept.push(merged); alive.push(true);
        const ni = kept.length - 1;
        adj[p] = adj[p].filter((i) => i !== l[0] && i !== l[1]); adj[p].push(ni);
        adj[q] = adj[q].filter((i) => i !== l[0] && i !== l[1]); adj[q].push(ni);
        adj[v] = [];
      }
      kept = kept.filter((e, i) => alive[i]);
    }

    // trace the merged faces
    const t2 = traceFaces(vx.length, vx, vy, kept);
    const halfOwner = (h) => (h & 1 ? kept[h >> 1].right : kept[h >> 1].left);
    const halfRegion = (h) => (h & 1 ? kept[h >> 1].rr : kept[h >> 1].rl);
    const halfOther = (h) => (h & 1 ? kept[h >> 1].left : kept[h >> 1].right);
    const halfOtherRegion = (h) => (h & 1 ? kept[h >> 1].rl : kept[h >> 1].rr);
    const outers = [], holes = [];
    t2.faces.forEach((f, fi) => {
      const owner = halfOwner(f.halfs[0]);
      if (owner === null) return;
      for (const h of f.halfs) if (halfOwner(h) !== owner) { notes.push('mixed owners on one loop'); break; }
      const pts = f.halfs.map((h) => [vx[t2.from[h]], vy[t2.from[h]]]);
      const item = { owner, face: fi, halfs: f.halfs, pts, area2: f.area2, holes: [] };
      (f.area2 > 0 ? outers : holes).push(item);
    });
    for (const hole of holes) {
      const p = samplePoint(t2.faces[hole.face], t2.from, t2.to, vx, vy);
      let best = null;
      for (const o of outers) {
        if (o.owner !== hole.owner || o.area2 <= -hole.area2) continue;
        if (best && best.area2 <= o.area2) continue;
        if (pointInPoly(p[0], p[1], o.pts)) best = o;
      }
      if (best) best.holes.push(hole);
      else notes.push('a hole without an outline around it was dropped');
    }

    // stable order: by owner order of first appearance in the regions, then top-left first
    const ownerOrder = new Map();
    regions.forEach((r) => { if (!r.solid && !ownerOrder.has(r.owner)) ownerOrder.set(r.owner, ownerOrder.size); });
    const topLeft = (o) => { let y = Infinity, x = Infinity; for (const p of o.pts) if (p[1] < y || (p[1] === y && p[0] < x)) { y = p[1]; x = p[0]; } return [y, x]; };
    outers.forEach((o) => { o.tl = topLeft(o); });
    outers.sort((a, b) => (ownerOrder.get(a.owner) - ownerOrder.get(b.owner)) || (a.tl[0] - b.tl[0]) || (a.tl[1] - b.tl[1]));

    const sectors = [], walls = [], wallOfHalf = new Map();
    outers.forEach((o, si) => {
      const sec = { owner: o.owner, wallptr: walls.length, wallnum: 0, area: o.area2 / 2 - o.holes.reduce((s, h) => s - h.area2 / 2, 0), loops: 1 + o.holes.length };
      for (const loop of [o].concat(o.holes)) {
        // start each loop at its top-left corner so output is stable
        let start = 0;
        loop.halfs.forEach((h, i) => {
          const a = t2.from[h], b = t2.from[loop.halfs[start]];
          if (vy[a] < vy[b] || (vy[a] === vy[b] && vx[a] < vx[b])) start = i;
        });
        const hs = loop.halfs.slice(start).concat(loop.halfs.slice(0, start));
        const first = walls.length;
        hs.forEach((h, i) => {
          wallOfHalf.set(h, walls.length);
          walls.push({ x: vx[t2.from[h]], y: vy[t2.from[h]], point2: i + 1 < hs.length ? walls.length + 1 : first, nextwall: -1, nextsector: -1,
            sector: si, owner: o.owner, other: halfOther(h), region: halfRegion(h), otherRegion: halfOtherRegion(h), half: h });
        });
      }
      sec.wallnum = walls.length - sec.wallptr;
      sectors.push(sec);
    });
    for (const w of walls) {
      const t = wallOfHalf.get(w.half ^ 1);
      if (t !== undefined) { w.nextwall = t; w.nextsector = walls[t].sector; }
      delete w.half;
    }
    return { sectors, walls, notes };
  }

  // ---- shape helpers -----------------------------------------------------------------------------------
  const rectPoly = (x1, y1, x2, y2) => {
    const a = Math.min(x1, x2), b = Math.min(y1, y2), c = Math.max(x1, x2), d = Math.max(y1, y2);
    return [[a, b], [c, b], [c, d], [a, d]];
  };
  function circlePoly(cx, cy, r, sides) {
    sides = Math.max(3, Math.min(64, sides || (r > 2048 ? 24 : r > 768 ? 16 : 12)));
    const pts = [];
    for (let i = 0; i < sides; i++) {
      const a = (i + 0.5) / sides * Math.PI * 2;
      const p = [Math.round(cx + Math.cos(a) * r), Math.round(cy + Math.sin(a) * r)];
      if (!pts.length || pts[pts.length - 1][0] !== p[0] || pts[pts.length - 1][1] !== p[1]) pts.push(p);
    }
    return pts;
  }
  function polyBox(pts) {
    let x0 = Infinity, y0 = Infinity, x1 = -Infinity, y1 = -Infinity;
    for (const p of pts) { x0 = Math.min(x0, p[0]); y0 = Math.min(y0, p[1]); x1 = Math.max(x1, p[0]); y1 = Math.max(y1, p[1]); }
    return [x0, y0, x1, y1];
  }
  function polyCentroid(pts) {
    let a = 0, cx = 0, cy = 0;
    for (let i = 0; i < pts.length; i++) {
      const p = pts[i], q = pts[(i + 1) % pts.length], c = p[0] * q[1] - q[0] * p[1];
      a += c; cx += (p[0] + q[0]) * c; cy += (p[1] + q[1]) * c;
    }
    if (!a) { const b = polyBox(pts); return [(b[0] + b[2]) / 2, (b[1] + b[3]) / 2]; }
    return [cx / (3 * a), cy / (3 * a)];
  }

  const api = { buildSectors, cutSegments, traceFaces, area2, pointInPoly, rectPoly, circlePoly, polyBox, polyCentroid, orient };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.MSGeometry = api;
})(typeof window !== 'undefined' ? window : this);
