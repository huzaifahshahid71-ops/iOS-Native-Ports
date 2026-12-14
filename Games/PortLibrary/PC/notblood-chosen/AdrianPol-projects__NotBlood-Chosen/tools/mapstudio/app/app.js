// Blood Map Studio: the editor. The map script (JSON, the same the command line and the agents use) is
// what is edited; every change compiles it again (a few milliseconds) and the 2D view, the problems and
// the 3D walk show the result. Rooms, templates, doors, things, switches and links are drawn, picked,
// moved, resized and changed here; anything else can be typed in the Script tab.
(function () {
  'use strict';
  const $ = (id) => document.getElementById(id);
  const C = window.MSCompile, TP = window.MSTemplates, T = window.MSTextures, B = window.MSBlood, K = window.MSCheck, V = window.MSValidate, GEO = window.MapGeo, MF = window.MapFile, GF = window.GameFiles;
  const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));
  const clone = (o) => JSON.parse(JSON.stringify(o));
  const SAVE_KEY = 'mapstudio.script';
  const DIR_KEYS = ['east_of', 'west_of', 'north_of', 'south_of'];
  const PLACE_KEYS = DIR_KEYS.concat(['gap', 'align', 'offset', 'place', 'margin']);

  const st = {
    script: null, res: null, map: null, imap: null, problems: [], sel: null, tool: 'select', view: { x: 0, y: 0, scale: 0.05 },
    undo: [], redo: [], showLinks: true, arg: { thing: 'axe zombie', template: 'house', conn: 'door', key: '', kind: 'switch', look: 'lever', facing: 'south', action: 'auto', grid: 128 },
    drag: null, first: null, mouse: null, pointers: new Map(), gesture: null, monsters: true, texPick: null,
  };

  // ---- the script ----------------------------------------------------------------------------------------
  const EMPTY = { name: 'mymap', mode: 'bloodbath', theme: 'castle', rooms: [{ id: 'yard', rect: [0, 0, 12288, 12288], sky: true }], use: [{ template: 'bloodbath starts', rooms: ['yard'], count: 8 }, { template: 'weapons', rooms: ['yard'] }] };
  function load(script, keepView) {
    st.script = script; st.sel = null; st.first = null;
    compile();
    if (!keepView) fit();
    renderAll();
  }
  function save() { try { localStorage.setItem(SAVE_KEY, JSON.stringify(st.script)); } catch (e) { /* full or private */ } }
  // every change: undo point, change, save, build again
  function edit(fn, keepSel) {
    const before = JSON.stringify(st.script);
    try { fn(st.script); } catch (e) { toast('Could not do that: ' + e.message); st.script = JSON.parse(before); return; }
    if (JSON.stringify(st.script) === before) return;
    st.undo.push(before); if (st.undo.length > 200) st.undo.shift();
    st.redo = [];
    if (!keepSel && st.sel && !getAt(st.sel.at)) st.sel = null;
    save(); compile(); renderAll();
  }
  function undo() { if (!st.undo.length) return; st.redo.push(JSON.stringify(st.script)); st.script = JSON.parse(st.undo.pop()); if (st.sel && !getAt(st.sel.at)) st.sel = null; save(); compile(); renderAll(); }
  function redo() { if (!st.redo.length) return; st.undo.push(JSON.stringify(st.script)); st.script = JSON.parse(st.redo.pop()); save(); compile(); renderAll(); }

  // paths like rooms[2].inside[0] or use[3]
  function parsePath(at) {
    const m = /^((?:\w+\[\d+\]\.?)+)/.exec(String(at || '').trim());
    if (!m) return null;
    return [...m[1].matchAll(/(\w+)\[(\d+)\]/g)].map((x) => [x[1], +x[2]]);
  }
  function getAt(at, script) {
    const p = parsePath(at);
    if (!p) return null;
    let o = script || st.script;
    for (const [k, i] of p) { if (!o || !Array.isArray(o[k])) return null; o = o[k][i]; }
    return o || null;
  }
  function listOf(at) {
    const p = parsePath(at);
    if (!p) return null;
    let o = st.script;
    for (let n = 0; n < p.length - 1; n++) o = o[p[n][0]][p[n][1]];
    const [k, i] = p[p.length - 1];
    return { list: o[k], i };
  }
  const topPath = (at) => { const p = parsePath(at); return p ? p.map(([k, i]) => `${k}[${i}]`).join('.') : null; };
  function ids() {
    const out = new Set();
    const walk = (o) => { if (Array.isArray(o)) o.forEach(walk); else if (o && typeof o === 'object') { if (typeof o.id === 'string' && o.id) out.add(o.id); Object.values(o).forEach(walk); } };
    walk(st.script);
    if (st.res) for (const k of st.res.compiler.byId.keys()) out.add(k);
    return out;
  }
  function uniq(base) {
    base = String(base || 'x').toLowerCase().replace(/[^a-z0-9_]+/g, '_').replace(/^_+|_+$/g, '') || 'x';
    const have = ids();
    for (let n = 1; ; n++) if (!have.has(base + n)) return base + n;
  }
  function arrOf(script, k) { if (!Array.isArray(script[k])) script[k] = []; return script[k]; }

  // ---- building ------------------------------------------------------------------------------------------
  function compile() {
    const t0 = performance.now();
    let r;
    try { r = C.compile(st.script, { keepGoing: true }); } catch (e) { r = null; st.problems = [{ level: 'error', at: 'script', message: e.message }]; }
    st.res = r;
    st.map = r ? (r.map || r.partial) : null;
    st.imap = r && r.compiler ? r.compiler.map : null;
    st.problems = [];
    if (r) {
      for (const p of r.report.errors.concat(r.report.warnings, r.report.notes)) st.problems.push(p);
      if (r.map) {
        try {
          const c = K.check(r.map, { mode: r.compiler.mode, names: r.summary.names, skip: new Set(r.summary.windows), strict: true });
          st.check = c;
          for (const p of c.problems) st.problems.push(p);
        } catch (e) { st.problems.push({ level: 'warning', at: 'checker', message: 'the checker stopped: ' + e.message }); }
      }
    }
    st.buildMs = performance.now() - t0;
    st.paths = null;
  }

  // ---- the 2D view ---------------------------------------------------------------------------------------
  const cv = $('cv'), ctx = cv.getContext('2d');
  const toScreen = (x, y) => [(x - st.view.x) * st.view.scale + cv.clientWidth / 2, (y - st.view.y) * st.view.scale + cv.clientHeight / 2];
  const toWorld = (sx, sy) => [(sx - cv.clientWidth / 2) / st.view.scale + st.view.x, (sy - cv.clientHeight / 2) / st.view.scale + st.view.y];
  const snap = (v, g) => Math.round(v / (g || st.arg.grid)) * (g || st.arg.grid);
  function resize() {
    const dpr = Math.min(2, window.devicePixelRatio || 1);
    cv.width = Math.round(cv.clientWidth * dpr); cv.height = Math.round(cv.clientHeight * dpr);
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
    draw();
  }
  function bounds(map) {
    let x0 = Infinity, y0 = Infinity, x1 = -Infinity, y1 = -Infinity;
    for (const w of (map ? map.walls : [])) { x0 = Math.min(x0, w.x); y0 = Math.min(y0, w.y); x1 = Math.max(x1, w.x); y1 = Math.max(y1, w.y); }
    return isFinite(x0) ? [x0, y0, x1, y1] : [0, 0, 8192, 8192];
  }
  function fit() {
    const b = bounds(st.map);
    st.view.x = (b[0] + b[2]) / 2; st.view.y = (b[1] + b[3]) / 2;
    st.view.scale = Math.min((cv.clientWidth || 800) / (b[2] - b[0] + 2048), (cv.clientHeight || 600) / (b[3] - b[1] + 2048));
    draw();
  }
  function sectorPaths() {
    if (st.paths) return st.paths;
    const m = st.imap || st.map;
    st.paths = m ? m.sectors.map((s, i) => { const loops = V.loopsOf(m, i); return loops ? loops.map((l) => l.map((k) => [m.walls[k].x, m.walls[k].y])) : []; }) : [];
    let fmin = Infinity, fmax = -Infinity;
    if (m) for (const s of m.sectors) { fmin = Math.min(fmin, -s.floorz); fmax = Math.max(fmax, -s.floorz); }
    st.frange = [fmin, fmax];
    return st.paths;
  }
  function sectorColor(i) {
    const s = st.imap.sectors[i], o = s.owner || {}, h = (-s.floorz - st.frange[0]) / Math.max(1, st.frange[1] - st.frange[0]);
    const l = 14 + h * 30;
    if (o.solid) return `hsl(20 10% ${8 + h * 20}%)`;
    if (o.liquid) return o.liquid.kind === 'lava' ? `hsl(18 80% ${25 + h * 15}%)` : o.liquid.kind === 'blood' ? `hsl(355 70% ${20 + h * 15}%)` : `hsl(205 60% ${22 + h * 15}%)`;
    if (o.piece === 'door') return `hsl(30 45% ${l + 8}%)`;
    if (o.piece === 'window') return `hsl(200 20% ${l + 6}%)`;
    if (o.move) return `hsl(170 45% ${l + 6}%)`;
    if (o.secret) return `hsl(285 30% ${l + 4}%)`;
    if (o.sky) return `hsl(110 18% ${l}%)`;
    return `hsl(350 12% ${l}%)`;
  }
  const THING_COLORS = { Monster: '#ff5a4a', Weapon: '#ff9a2e', Ammo: '#e8d24a', Key: '#ffd54a', Health: '#4ee06a', Armor: '#5a8cff', 'Power-up': '#c07aff', Start: '#7affc9', Switch: '#dddddd', Trap: '#ff6a3a', Hazard: '#ff6a3a', Decoration: '#a08a70', Light: '#ffe2a0' };
  function spriteColor(sp) {
    const def = sp.src && sp.src.def;
    if (sp.type === 1 || sp.type === 2) return THING_COLORS.Start;
    if (sp.type >= 20 && sp.type <= 23) return THING_COLORS.Switch;
    if (def && THING_COLORS[def.group]) return THING_COLORS[def.group];
    if (sp.type >= 200 && sp.type < 255) return THING_COLORS.Monster;
    return '#8a7a70';
  }
  function selSectors() {
    const out = new Set();
    if (!st.sel || !st.imap) return out;
    const at = st.sel.at;
    st.imap.sectors.forEach((s, i) => {
      const o = s.owner; if (!o) return;
      const oat = o.conn ? o.conn.at : o.at;
      if (topPath(oat) === at || (st.sel.kind === 'room' && o.parent && isInside(o, at))) out.add(i);
    });
    return out;
  }
  const isInside = (o, at) => { for (let p = o.parent; p; p = p.parent) if (topPath(p.at) === at && !p.conn) return true; return false; };
  function selSprites() {
    const out = new Set();
    if (!st.sel || !st.imap) return out;
    st.imap.sprites.forEach((sp, i) => { if (sp.src && topPath(sp.src.at) === st.sel.at) out.add(i); });
    return out;
  }
  // the box of a selected room or template, from the build
  function selBox() {
    if (!st.sel || !st.res) return null;
    const c = st.res.compiler;
    if (st.sel.kind === 'use') { const u = getAt(st.sel.at); return u && c.templateBoxes ? c.templateBoxes[u.id || autoUseId(st.sel.at)] || null : null; }
    if (st.sel.kind === 'room') { const r = c.rooms.find((q) => topPath(q.at) === st.sel.at && q.poly); return r ? r.box : null; }
    return null;
  }
  function autoUseId(at) { const u = getAt(at), i = parsePath(at)[0][1]; return u ? (u.id != null ? String(u.id) : `${String(u.template || u.use || u.name).toLowerCase().replace(/[^a-z0-9]+/g, '_')}${i + 1}`) : null; }
  function resizable() {
    if (!st.sel) return false;
    const o = getAt(st.sel.at);
    if (!o) return false;
    if (st.sel.kind === 'room') return !o.poly && !o.circle && !o.rects && !o.stairs;
    if (st.sel.kind === 'use') { const t = TP.list().find((q) => q.name === (TP.get(o.template) || {}).name); return !!(t && t.options.size && Array.isArray(t.options.size.default)); }
    return false;
  }

  function draw() {
    const W = cv.clientWidth, H = cv.clientHeight;
    ctx.clearRect(0, 0, W, H);
    // grid
    const sc = st.view.scale;
    for (const [g, col] of [[st.arg.grid * Math.max(1, 2 ** Math.ceil(Math.log2(10 / (st.arg.grid * sc)))), '#1a1314'], [8192, '#271c1e']]) {
      if (g * sc < 6) continue;
      ctx.strokeStyle = col; ctx.lineWidth = 1; ctx.beginPath();
      const [wx0, wy0] = toWorld(0, 0), [wx1, wy1] = toWorld(W, H);
      for (let x = Math.floor(wx0 / g) * g; x <= wx1; x += g) { const sx = Math.round(toScreen(x, 0)[0]) + 0.5; ctx.moveTo(sx, 0); ctx.lineTo(sx, H); }
      for (let y = Math.floor(wy0 / g) * g; y <= wy1; y += g) { const sy = Math.round(toScreen(0, y)[1]) + 0.5; ctx.moveTo(0, sy); ctx.lineTo(W, sy); }
      ctx.stroke();
    }
    const m = st.imap;
    if (m && m.sectors.length) {
      const paths = sectorPaths(), ss = selSectors(), drag = st.drag && st.drag.kind === 'move' && st.drag.moved ? st.drag : null;
      paths.forEach((loops, i) => {
        ctx.beginPath();
        for (const loop of loops) loop.forEach(([x, y], k) => { const [sx, sy] = toScreen(x, y); if (k) ctx.lineTo(sx, sy); else ctx.moveTo(sx, sy); });
        ctx.closePath();
        ctx.fillStyle = sectorColor(i); ctx.fill('evenodd');
        if (ss.has(i)) { ctx.fillStyle = 'rgba(200,48,44,.28)'; ctx.fill('evenodd'); }
      });
      // walls: solid ones bright, steps and openings faint
      ctx.lineWidth = 1;
      for (let k = 0; k < m.walls.length; k++) {
        const w = m.walls[k], w2 = m.walls[w.point2];
        if (w.nextwall >= 0 && w.nextwall < k) continue;
        let col = '#d8cfc8';
        if (w.nextsector >= 0) { const a = m.sectors[w.nextsector], s2 = m.sectors[(m.walls[w.nextwall] || {}).nextsector]; col = a && s2 && Math.abs(a.floorz - s2.floorz) > 16 * 64 ? '#8a7a74' : '#4a3a3e'; }
        ctx.strokeStyle = col; ctx.beginPath();
        const [ax, ay] = toScreen(w.x, w.y), [bx, by] = toScreen(w2.x, w2.y); ctx.moveTo(ax, ay); ctx.lineTo(bx, by); ctx.stroke();
      }
      // sprites
      const sp0 = selSprites();
      m.sprites.forEach((sp, i) => {
        if (sp.statnum === 10 && !(sp.type === 8)) return;
        if (sp.cstat & 32768 && sp.type !== 8) return;
        let [sx, sy] = toScreen(sp.x, sp.y);
        if (drag && sp0.has(i)) { sx += drag.dx * sc; sy += drag.dy * sc; }
        const r = Math.max(2.5, Math.min(7, 96 * sc));
        ctx.fillStyle = spriteColor(sp);
        if (sp.type >= 20 && sp.type <= 23) ctx.fillRect(sx - r, sy - r, r * 2, r * 2);
        else { ctx.beginPath(); ctx.arc(sx, sy, r, 0, Math.PI * 2); ctx.fill(); }
        if (sp.type === 1 || sp.type === 2 || (sp.type >= 200 && sp.type < 255)) {
          const a = (sp.ang / 2048) * Math.PI * 2; ctx.strokeStyle = ctx.fillStyle; ctx.lineWidth = 1.5;
          ctx.beginPath(); ctx.moveTo(sx, sy); ctx.lineTo(sx + Math.cos(a) * r * 2.4, sy + Math.sin(a) * r * 2.4); ctx.stroke();
        }
        if (sp0.has(i)) { ctx.strokeStyle = '#fff'; ctx.lineWidth = 2; ctx.beginPath(); ctx.arc(sx, sy, r + 3, 0, Math.PI * 2); ctx.stroke(); }
      });
      if (st.showLinks) drawLinks(m);
      drawLabels();
      // the selection's outline while moving, and resize handles
      const box = selBox();
      if (box) {
        let b = box.slice();
        if (drag) b = [b[0] + drag.dx, b[1] + drag.dy, b[2] + drag.dx, b[3] + drag.dy];
        if (st.drag && st.drag.kind === 'resize') b = st.drag.box;
        const [ax, ay] = toScreen(b[0], b[1]), [bx, by] = toScreen(b[2], b[3]);
        ctx.setLineDash([6, 4]); ctx.strokeStyle = '#ff6a5a'; ctx.lineWidth = 1.5; ctx.strokeRect(ax, ay, bx - ax, by - ay); ctx.setLineDash([]);
        if (resizable()) { ctx.fillStyle = '#ff6a5a'; for (const [hx, hy] of [[ax, ay], [bx, ay], [ax, by], [bx, by]]) ctx.fillRect(hx - 5, hy - 5, 10, 10); }
        if (drag || (st.drag && st.drag.kind === 'resize')) { ctx.fillStyle = '#fff'; ctx.font = '12px system-ui'; ctx.fillText(`${Math.round(b[2] - b[0])} × ${Math.round(b[3] - b[1])}`, ax + 4, ay - 6); }
      }
    } else {
      ctx.fillStyle = '#a59490'; ctx.font = '15px system-ui'; ctx.textAlign = 'center';
      ctx.fillText(st.problems.some((p) => p.level === 'error') ? 'The script has errors: see Problems' : 'Draw a room (R) or place a template (P)', W / 2, H / 2); ctx.textAlign = 'left';
    }
    // tool previews
    if (st.drag && st.drag.kind === 'room') {
      const [a, b] = [st.drag.a, st.drag.b], [ax, ay] = toScreen(Math.min(a[0], b[0]), Math.min(a[1], b[1])), [bx, by] = toScreen(Math.max(a[0], b[0]), Math.max(a[1], b[1]));
      ctx.fillStyle = 'rgba(200,48,44,.2)'; ctx.fillRect(ax, ay, bx - ax, by - ay); ctx.strokeStyle = '#ff6a5a'; ctx.strokeRect(ax, ay, bx - ax, by - ay);
      ctx.fillStyle = '#fff'; ctx.font = '12px system-ui'; ctx.fillText(`${Math.abs(b[0] - a[0])} × ${Math.abs(b[1] - a[1])}`, ax + 4, ay - 6);
    }
    if (st.tool === 'template' && st.mouse) {
      try {
        const u = { template: st.arg.template, facing: st.arg.facing }, sz = TP.size(st.arg.template, u);
        const k = TP.turnDir ? 0 : 0; void k;
        const p = [snap(st.mouse[0]), snap(st.mouse[1])], [ax, ay] = toScreen(p[0] - sz[0] / 2, p[1] - sz[1] / 2), [bx, by] = toScreen(p[0] + sz[0] / 2, p[1] + sz[1] / 2);
        ctx.setLineDash([5, 4]); ctx.strokeStyle = '#e8a33c'; ctx.strokeRect(ax, ay, bx - ax, by - ay); ctx.setLineDash([]);
        ctx.fillStyle = '#e8a33c'; ctx.font = '12px system-ui'; ctx.fillText(st.arg.template, ax + 4, ay + 14);
      } catch (e) { /* unknown template */ }
    }
    if (st.first && st.mouse) {
      const [ax, ay] = toScreen(st.first.p[0], st.first.p[1]), [bx, by] = toScreen(st.mouse[0], st.mouse[1]);
      ctx.strokeStyle = '#e8a33c'; ctx.lineWidth = 2; ctx.setLineDash([6, 4]); ctx.beginPath(); ctx.moveTo(ax, ay); ctx.lineTo(bx, by); ctx.stroke(); ctx.setLineDash([]);
    }
  }
  function drawLabels() {
    const c = st.res && st.res.compiler;
    if (!c) return;
    ctx.font = '12px system-ui'; ctx.textAlign = 'center';
    const done = new Set();
    for (const r of c.rooms) {
      if (!r.poly || r.conn || r.stepOf || !r.id || r.id[0] === '#' || done.has(r.id)) continue;
      const b = r.box, w = (b[2] - b[0]) * st.view.scale, h = (b[3] - b[1]) * st.view.scale;
      if (w < 40 || h < 16) continue;
      const isPart = r.id.includes('.');
      if (isPart && w < 90) continue;
      done.add(r.id);
      const [sx, sy] = toScreen((b[0] + b[2]) / 2, (b[1] + b[3]) / 2);
      ctx.fillStyle = isPart ? 'rgba(220,200,190,.45)' : 'rgba(255,240,230,.85)';
      ctx.fillText(r.id, sx, sy + (isPart ? 12 : 0));
    }
    for (const [id, b] of Object.entries(c.templateBoxes || {})) {
      const [ax, ay] = toScreen(b[0], b[1]), [bx, by] = toScreen(b[2], b[3]);
      ctx.setLineDash([2, 4]); ctx.strokeStyle = 'rgba(232,163,60,.5)'; ctx.lineWidth = 1; ctx.strokeRect(ax, ay, bx - ax, by - ay); ctx.setLineDash([]);
      if (bx - ax > 50) { ctx.fillStyle = 'rgba(232,163,60,.8)'; ctx.textAlign = 'left'; ctx.fillText(id, ax + 3, ay + 12); ctx.textAlign = 'center'; }
    }
    ctx.textAlign = 'left';
  }
  // tx -> rx as arrows
  function objPos(m, kind, i) {
    if (kind === 'sprite') return [m.sprites[i].x, m.sprites[i].y];
    if (kind === 'wall') { const w = m.walls[i], w2 = m.walls[w.point2]; return [(w.x + w2.x) / 2, (w.y + w2.y) / 2]; }
    const s = m.sectors[i]; let x = 0, y = 0; for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) { x += m.walls[k].x; y += m.walls[k].y; } return [x / s.wallnum, y / s.wallnum];
  }
  function drawLinks(m) {
    const tx = new Map(), rx = new Map();
    const add = (map, ch, o) => { if (!map.has(ch)) map.set(ch, []); map.get(ch).push(o); };
    for (const [kind, list] of [['sector', m.sectors], ['wall', m.walls], ['sprite', m.sprites]]) list.forEach((o, i) => {
      const x = o.ext; if (!x) return;
      if (x.txID >= 100) add(tx, x.txID, { kind, i });
      if (x.rxID >= 100) add(rx, x.rxID, { kind, i });
      if (kind === 'sprite' && o.type === 22 && x.data1 === undefined) void 0;
    });
    ctx.strokeStyle = 'rgba(232,163,60,.75)'; ctx.fillStyle = 'rgba(232,163,60,.9)'; ctx.lineWidth = 1.5;
    const seen = new Set();
    for (const [ch, from] of tx) for (const a of from) for (const b of rx.get(ch) || []) {
      if (a.kind === b.kind && a.i === b.i) continue;
      const pa = objPos(m, a.kind, a.i), pb = objPos(m, b.kind, b.i);
      // one arrow per room pair, not per sector
      const key = Math.round(pa[0] / 256) + ',' + Math.round(pa[1] / 256) + '>' + (b.kind === 'sector' && m.sectors[b.i].owner ? (m.sectors[b.i].owner.id || b.i) : b.kind + b.i);
      if (seen.has(key)) continue; seen.add(key);
      const [ax, ay] = toScreen(pa[0], pa[1]), [bx, by] = toScreen(pb[0], pb[1]);
      const mx = (ax + bx) / 2 - (by - ay) * 0.15, my = (ay + by) / 2 + (bx - ax) * 0.15;
      ctx.beginPath(); ctx.moveTo(ax, ay); ctx.quadraticCurveTo(mx, my, bx, by); ctx.stroke();
      const ang = Math.atan2(by - my, bx - mx);
      ctx.beginPath(); ctx.moveTo(bx, by); ctx.lineTo(bx - Math.cos(ang - 0.4) * 9, by - Math.sin(ang - 0.4) * 9); ctx.lineTo(bx - Math.cos(ang + 0.4) * 9, by - Math.sin(ang + 0.4) * 9); ctx.fill();
    }
  }

  // ---- picking -----------------------------------------------------------------------------------------
  function spriteAt(sx, sy) {
    const m = st.imap; if (!m) return -1;
    let best = -1, bd = 10;
    m.sprites.forEach((sp, i) => { if (!sp.src) return; const [x, y] = toScreen(sp.x, sp.y), d = Math.hypot(x - sx, y - sy); if (d < bd) { bd = d; best = i; } });
    return best;
  }
  function sectorAtWorld(x, y) { const m = st.imap; if (!m || !m.sectors.length) return -1; try { return GEO.sectorAt(m, x, y, -1); } catch (e) { return -1; } }
  function ownerAt(x, y) { const s = sectorAtWorld(x, y); return s >= 0 ? st.imap.sectors[s].owner : null; }
  // the script object behind a place on the map
  function pick(sx, sy) {
    const si = spriteAt(sx, sy);
    if (si >= 0) {
      const src = st.imap.sprites[si].src, at = topPath(src.at);
      if (at && at.startsWith('use[')) return { kind: 'use', at: at.split('.')[0] };
      return { kind: src.switch ? 'switch' : 'thing', at, sprite: si };
    }
    const [x, y] = toWorld(sx, sy), o = ownerAt(x, y);
    if (!o) return null;
    const oat = topPath(o.conn ? o.conn.at : o.at);
    if (!oat) return null;
    if (oat.startsWith('use[')) return { kind: 'use', at: oat.split('.')[0], part: o.id };
    if (o.conn) return { kind: 'conn', at: oat, id: o.conn.id };
    // a room's step pieces belong to the room
    const r = o.stepOf || o;
    return { kind: 'room', at: topPath(r.at), id: r.id };
  }
  // the id a link can use for what was clicked (gives it one if it has none)
  function idFor(p, script) {
    if (!p) return null;
    if (p.kind === 'use') return p.part || autoUseId(p.at);
    const o = getAt(p.at, script);
    if (!o) return null;
    if (p.kind === 'room' && p.id && p.id[0] !== '#') return p.id;
    if (o.id) return String(o.id);
    const base = p.kind === 'room' ? 'room' : p.kind === 'conn' ? (o.type || 'door').replace(/\s+/g, '_') : p.kind === 'switch' ? 'switch' : String(o.thing || o.monster || o.item || 'thing').split(' ').pop();
    o.id = uniq(base);
    return o.id;
  }
  function select(p) { st.sel = p && p.at ? p : null; renderInspector(); if (st.sel) showTab('right', 'pInspect'); draw(); }

  // ---- moving and resizing -------------------------------------------------------------------------------
  const shiftPt = (p, dx, dy) => [Math.round(+p[0] + dx), Math.round(+p[1] + dy)];
  function roomBox(at) { const r = st.res && st.res.compiler.rooms.find((q) => topPath(q.at) === at && q.poly); return r ? r.box : null; }
  function shiftRoom(r, at, dx, dy) {
    if (Array.isArray(r.rect)) r.rect = [r.rect[0] + dx, r.rect[1] + dy, r.rect[2] + dx, r.rect[3] + dy];
    else if (Array.isArray(r.at)) r.at = shiftPt(r.at, dx, dy);
    else if (Array.isArray(r.center)) r.center = shiftPt(r.center, dx, dy);
    else if (Array.isArray(r.rects)) r.rects = r.rects.map((q) => [q[0] + dx, q[1] + dy, q[2] + dx, q[3] + dy]);
    else if (Array.isArray(r.poly)) r.poly = r.poly.map((q) => shiftPt(q, dx, dy));
    else if (Array.isArray(r.circle)) r.circle = [r.circle[0] + dx, r.circle[1] + dy, r.circle[2]];
    else { const b = roomBox(at); if (b) { r.rect = [b[0] + dx, b[1] + dy, b[2] + dx, b[3] + dy]; for (const k of PLACE_KEYS.concat(['size'])) delete r[k]; } }
    for (const k of ['things', 'items', 'monsters', 'decorations', 'switches']) for (const t of (Array.isArray(r[k]) ? r[k] : [])) if (Array.isArray(t.at)) t.at = shiftPt(t.at, dx, dy);
    for (const k of ['inside', 'children', 'parts']) (Array.isArray(r[k]) ? r[k] : []).forEach((c, i) => shiftRoom(c, `${at}.${k}[${i}]`, dx, dy));
    // rooms, templates and things placed in it with exact positions go along
    if (r.id) {
      (st.script.rooms || []).forEach((q, i) => { if (q !== r && q.in === r.id && hasAbsPos(q)) shiftRoom(q, `rooms[${i}]`, dx, dy); });
      (st.script.use || []).forEach((u) => { if (u.in === r.id) { if (Array.isArray(u.at)) u.at = shiftPt(u.at, dx, dy); else if (Array.isArray(u.center)) u.center = shiftPt(u.center, dx, dy); } });
      for (const k of ['things', 'switches']) (st.script[k] || []).forEach((t) => { if (t.room === r.id && Array.isArray(t.at)) t.at = shiftPt(t.at, dx, dy); });
    }
  }
  const hasAbsPos = (q) => ['rect', 'rects', 'poly', 'circle', 'center'].some((k) => Array.isArray(q[k])) || (Array.isArray(q.at) && Array.isArray(q.size));
  function shiftSel(dx, dy) {
    if (!dx && !dy) return;
    const sel = st.sel;
    edit(() => {
      const o = getAt(sel.at);
      if (!o) return;
      if (sel.kind === 'room') shiftRoom(o, sel.at, dx, dy);
      else if (sel.kind === 'use') {
        if (Array.isArray(o.at)) o.at = shiftPt(o.at, dx, dy);
        else if (Array.isArray(o.center)) o.center = shiftPt(o.center, dx, dy);
        else { const b = st.res.compiler.templateBoxes[o.id || autoUseId(sel.at)]; if (b) { o.at = [b[0] + dx, b[1] + dy]; for (const k of PLACE_KEYS) delete o[k]; } }
      } else if (sel.kind === 'thing' || sel.kind === 'switch') {
        const sp = st.imap.sprites[sel.sprite != null ? sel.sprite : [...selSprites()][0]];
        if (Array.isArray(o.at)) o.at = shiftPt(o.at, dx, dy);
        else if (sp) { o.at = [sp.x + dx, sp.y + dy]; delete o.spot; delete o.offset; delete o.place; }
      }
    }, true);
  }
  function resizeSel(b) {
    const sel = st.sel;
    b = [Math.min(b[0], b[2]), Math.min(b[1], b[3]), Math.max(b[0], b[2]), Math.max(b[1], b[3])];
    if (b[2] - b[0] < 256 || b[3] - b[1] < 256) { toast('Too small: rooms are at least 256 across'); return; }
    edit(() => {
      const o = getAt(sel.at);
      if (sel.kind === 'room') { o.rect = b.map(Math.round); for (const k of PLACE_KEYS.concat(['size', 'at', 'center'])) delete o[k]; }
      else { o.size = [Math.round(b[2] - b[0]), Math.round(b[3] - b[1])]; o.at = [Math.round(b[0]), Math.round(b[1])]; delete o.center; for (const k of PLACE_KEYS) delete o[k]; }
    }, true);
  }

  // ---- the tools -----------------------------------------------------------------------------------------
  const TOOLS = [['select', 'Select', 'V', 'Pick and move things; drag a corner to resize'], ['room', '▭ Room', 'R', 'Drag to draw a room (inside another, it becomes part of it)'],
    ['door', 'Door', 'D', 'Click a room, then the room next to it'], ['thing', 'Thing', 'T', 'Click to place the thing (pick it in Add)'], ['switch', 'Switch', 'S', 'Click in a room near a wall'],
    ['template', 'Template', 'P', 'Click to place the template (pick it in Add)'], ['link', 'Link', 'L', 'Click what triggers, then what it acts on']];
  function setTool(t) {
    st.tool = t; st.first = null; st.drag = null;
    document.querySelectorAll('#tools button').forEach((b) => b.classList.toggle('on', b.dataset.t === t));
    renderToolOpts();
    const d = TOOLS.find((x) => x[0] === t);
    $('hint').textContent = d ? d[3] : '';
    cv.style.cursor = t === 'select' ? 'default' : 'crosshair';
    draw();
  }
  function opt(label, html) { return `<label style="display:flex;gap:4px;align-items:center">${label}${html}</label>`; }
  function sel(id, list, cur) { return `<select id="${id}">${list.map((v) => { const [val, txt] = Array.isArray(v) ? v : [v, v]; return `<option value="${esc(val)}"${String(val) === String(cur) ? ' selected' : ''}>${esc(txt)}</option>`; }).join('')}</select>`; }
  function renderToolOpts() {
    const el = $('toolopts'), a = st.arg;
    let h = '';
    if (st.tool === 'door') h = opt('', sel('oConn', ['door', 'opening', 'window', 'secret door', 'corridor'], a.conn)) + opt('key ', sel('oKey', [['', 'none'], ...Object.keys(B.KEYS).map((k) => [k, k])], a.key));
    if (st.tool === 'thing') h = opt('', `<input id="oThing" list="dlThings" value="${esc(a.thing)}" style="width:170px">`) + '<span class="note">or pick one in Add</span>';
    if (st.tool === 'switch') h = opt('', sel('oKind', ['switch', 'button', 'once'], a.kind)) + opt('', sel('oLook', Object.keys(B.SWITCH_LOOKS), a.look));
    if (st.tool === 'template') h = opt('', sel('oTpl', TP.list().map((t) => [t.name, t.name]), a.template)) + opt('door faces ', sel('oFacing', ['south', 'west', 'north', 'east'], a.facing));
    if (st.tool === 'link') h = opt('does ', sel('oAction', ['auto', 'open', 'close', 'toggle', 'on', 'off', 'unlock', 'lock', 'spawn', 'wake', 'explode', 'fire'], a.action)) + `<span class="note">${st.first ? 'now click what it acts on' : 'click what triggers it'}</span>`;
    if (st.tool === 'room') h = opt('grid ', sel('oGrid', [16, 64, 128, 256, 512], a.grid));
    if (st.tool === 'select') h = opt('grid ', sel('oGrid', [16, 64, 128, 256, 512], a.grid));
    el.innerHTML = h; el.classList.toggle('on', !!h);
    const bind = (id, k, f) => { const e = $(id); if (e) e.onchange = e.oninput = () => { a[k] = f ? f(e.value) : e.value; draw(); }; };
    bind('oConn', 'conn'); bind('oKey', 'key'); bind('oThing', 'thing'); bind('oKind', 'kind'); bind('oLook', 'look'); bind('oTpl', 'template'); bind('oFacing', 'facing'); bind('oAction', 'action'); bind('oGrid', 'grid', Number);
  }
  // the room id to use for a place (null outside everything)
  function roomIdAt(x, y, size) {
    const o = ownerAt(x, y);
    if (!o) return null;
    let r = o.stepOf || o;
    if (r.conn) return null;
    // something big goes in the room around a small building, not inside it
    if (size) while (r && r.box && ((r.box[2] - r.box[0]) < size[0] + 256 || (r.box[3] - r.box[1]) < size[1] + 256)) r = r.parent;
    while (r && !(r.id && r.id[0] !== '#')) r = r.parent;
    return r ? r.id : null;
  }
  function useTool(p) {
    const [x, y] = p, t = st.tool, a = st.arg;
    if (t === 'thing') {
      if (!B.thing(a.thing)) { toast(`"${a.thing}" is not a thing; pick one in Add`); return; }
      const room = roomIdAt(x, y);
      if (sectorAtWorld(x, y) < 0) { toast('Things go inside rooms'); return; }
      edit((s) => { const th = { thing: a.thing, at: [snap(x, 16), snap(y, 16)] }; if (room) th.room = room; arrOf(s, 'things').push(th); st.sel = { kind: 'thing', at: `things[${s.things.length - 1}]` }; });
    } else if (t === 'switch') {
      const room = roomIdAt(x, y);
      if (!room) { toast('Switches go in a room with an id'); return; }
      edit((s) => { const id = uniq(a.kind === 'button' ? 'button' : 'switch'); const sw = { id, room, at: [Math.round(x), Math.round(y)], kind: a.kind, look: a.look }; arrOf(s, 'switches').push(sw); st.sel = { kind: 'switch', at: `switches[${s.switches.length - 1}]` }; });
      toast('Switch placed. Use Link (L) to say what it does.');
    } else if (t === 'template') {
      const name = TP.get(a.template) ? TP.get(a.template).name : a.template;
      const def = TP.list().find((q) => q.name === name);
      let size = null; try { size = TP.size(name, { facing: a.facing }); } catch (e) { size = null; }
      const room = roomIdAt(x, y, def && !def.free ? size : null);
      edit((s) => {
        const u = { template: name, id: uniq(name.replace(/\s+/g, '_')) };
        if (def && def.free) { u.rooms = room ? [room] : (s.rooms || []).filter((r) => r.id).slice(0, 4).map((r) => r.id); }
        else { u.center = [snap(x), snap(y)]; if (a.facing !== 'south') u.facing = a.facing; if (room) u.in = room; }
        arrOf(s, 'use').push(u); st.sel = { kind: 'use', at: `use[${s.use.length - 1}]` };
      });
    } else if (t === 'door' || t === 'link') {
      const p2 = pick(...toScreen(x, y));
      if (!p2) { toast('Click on a room' + (t === 'link' ? ', a door, a switch or a thing' : '')); return; }
      if (t === 'door' && !(p2.kind === 'room' || (p2.kind === 'use' && p2.part))) { toast('Click a room'); return; }
      if (!st.first) { st.first = { p: [x, y], pick: p2 }; renderToolOpts(); draw(); return; }
      const f = st.first.pick; st.first = null; renderToolOpts();
      if (t === 'door') {
        const A = f.kind === 'use' ? f.part : f.id, Bm = p2.kind === 'use' ? p2.part : p2.id;
        if (!A || !Bm || A[0] === '#' || Bm[0] === '#') { toast('Both rooms need an id (give them one in Selected)'); return; }
        if (A === Bm) { toast('Click two different rooms'); return; }
        edit((s) => { const c = { id: uniq(a.conn.replace(/\s+/g, '_')), type: a.conn, between: [A, Bm] }; if (a.key && a.conn !== 'opening' && a.conn !== 'window') c.key = a.key; arrOf(s, 'connections').push(c); st.sel = { kind: 'conn', at: `connections[${s.connections.length - 1}]` }; });
      } else {
        edit((s) => {
          const src = idFor(f, s), tgt = idFor(p2, s);
          if (!src || !tgt) throw new Error('those can\'t be linked');
          const l = { when: whenFor(f, src), do: a.action === 'auto' ? doFor(p2, s) : a.action, target: tgt };
          arrOf(s, 'links').push(l);
        });
        showTab('right', 'pLinks');
      }
    }
  }
  function whenFor(p, id) {
    if (p.kind === 'room') return 'enter ' + id;
    if (p.kind === 'conn') return id + ' opens';
    if (p.kind === 'thing') { const o = getAt(p.at), d = o && B.thing(o.thing || o.monster || o.item); if (d && d.dude) return id + ' dies'; if (d && d.item) return 'pick up ' + id; }
    return id;
  }
  function doFor(p, s) {
    if (p.kind === 'conn') return 'open';
    if (p.kind === 'room' || p.kind === 'use') { const o = st.res.compiler.byId.get(p.part || p.id); return o && o.move ? 'on' : 'on'; }
    const o = getAt(p.at, s), d = o && B.thing(o.thing || o.monster || o.item);
    if (d && d.type === 18) return 'spawn';
    if (d && d.dude) return 'wake';
    return 'on';
  }

  // ---- pointer input --------------------------------------------------------------------------------------
  cv.addEventListener('contextmenu', (e) => e.preventDefault());
  cv.addEventListener('pointerdown', (e) => {
    cv.setPointerCapture(e.pointerId);
    st.pointers.set(e.pointerId, [e.offsetX, e.offsetY]);
    hideMenu();
    if (st.pointers.size === 2) { st.drag = null; const [a, b] = [...st.pointers.values()]; st.gesture = { d: Math.hypot(a[0] - b[0], a[1] - b[1]), c: [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2] }; return; }
    const w = toWorld(e.offsetX, e.offsetY);
    if (e.button === 1 || e.button === 2 || (e.button === 0 && keysDown.Space)) { st.drag = { kind: 'pan', sx: e.offsetX, sy: e.offsetY, vx: st.view.x, vy: st.view.y, right: e.button === 2, moved: false }; return; }
    if (st.tool === 'room') { const p = [snap(w[0]), snap(w[1])]; st.drag = { kind: 'room', a: p, b: p }; return; }
    if (st.tool !== 'select') { useTool(w); return; }
    // resize handles
    const box = selBox();
    if (box && resizable()) {
      const corners = [[0, 1], [2, 1], [0, 3], [2, 3]];
      for (const [i, j] of corners) { const [hx, hy] = toScreen(box[i], box[j]); if (Math.abs(hx - e.offsetX) < 8 && Math.abs(hy - e.offsetY) < 8) { st.drag = { kind: 'resize', i, j, box: box.slice() }; return; } }
    }
    const p = pick(e.offsetX, e.offsetY);
    if (p && !(st.sel && st.sel.at === p.at)) select(p);
    if (!p) { select(null); st.drag = { kind: 'pan', sx: e.offsetX, sy: e.offsetY, vx: st.view.x, vy: st.view.y, moved: false }; return; }
    st.drag = { kind: 'move', w0: w, dx: 0, dy: 0, moved: false };
  });
  cv.addEventListener('pointermove', (e) => {
    const w = toWorld(e.offsetX, e.offsetY);
    st.mouse = w;
    $('coords').textContent = `${Math.round(w[0])}, ${Math.round(w[1])}` + (st.imap ? (() => { const s = sectorAtWorld(w[0], w[1]); if (s < 0) return ''; const o = st.imap.sectors[s].owner || {}; return `  ·  ${o.conn ? o.conn.id : (o.stepOf || o).id || ''}  floor ${-st.imap.sectors[s].floorz / 16}`; })() : '');
    if (!st.pointers.has(e.pointerId)) { if (st.tool === 'template' || st.first) draw(); return; }
    st.pointers.set(e.pointerId, [e.offsetX, e.offsetY]);
    if (st.gesture && st.pointers.size === 2) {
      const [a, b] = [...st.pointers.values()], d = Math.hypot(a[0] - b[0], a[1] - b[1]), c = [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2];
      st.view.x -= (c[0] - st.gesture.c[0]) / st.view.scale; st.view.y -= (c[1] - st.gesture.c[1]) / st.view.scale;
      zoomAt(c[0], c[1], d / st.gesture.d); st.gesture = { d, c }; draw(); return;
    }
    const d = st.drag;
    if (!d) return;
    if (d.kind === 'pan') { if (Math.abs(e.offsetX - d.sx) + Math.abs(e.offsetY - d.sy) > 3) d.moved = true; st.view.x = d.vx - (e.offsetX - d.sx) / st.view.scale; st.view.y = d.vy - (e.offsetY - d.sy) / st.view.scale; draw(); return; }
    const g = e.altKey ? 16 : st.arg.grid;
    if (d.kind === 'room') { d.b = [snap(w[0], g), snap(w[1], g)]; draw(); return; }
    if (d.kind === 'move') { d.dx = snap(w[0] - d.w0[0], g); d.dy = snap(w[1] - d.w0[1], g); if (d.dx || d.dy) d.moved = true; draw(); return; }
    if (d.kind === 'resize') { d.box[d.i] = snap(w[0], g); d.box[d.j] = snap(w[1], g); draw(); }
  });
  const endPointer = (e) => {
    st.pointers.delete(e.pointerId);
    if (st.pointers.size < 2) st.gesture = null;
    const d = st.drag; st.drag = null;
    if (!d) return;
    if (d.kind === 'pan' && d.right && !d.moved) { showMenu(e.clientX, e.clientY, toWorld(e.offsetX, e.offsetY)); return; }
    if (d.kind === 'room') {
      const [a, b] = [d.a, d.b], r = [Math.min(a[0], b[0]), Math.min(a[1], b[1]), Math.max(a[0], b[0]), Math.max(a[1], b[1])];
      if (r[2] - r[0] < 256 || r[3] - r[1] < 256) { draw(); if (r[2] - r[0] || r[3] - r[1]) toast('Drag a bigger room (at least 256 across)'); return; }
      const parent = roomIdAt((r[0] + r[2]) / 2, (r[1] + r[3]) / 2);
      edit((s) => { const room = { id: uniq('room'), rect: r }; if (parent) room.in = parent; arrOf(s, 'rooms').push(room); st.sel = { kind: 'room', at: `rooms[${s.rooms.length - 1}]` }; });
      return;
    }
    if (d.kind === 'move' && d.moved) { shiftSel(d.dx, d.dy); return; }
    if (d.kind === 'resize') { resizeSel(d.box); return; }
    draw();
  };
  cv.addEventListener('pointerup', endPointer); cv.addEventListener('pointercancel', endPointer);
  function zoomAt(sx, sy, f) {
    const [wx, wy] = toWorld(sx, sy);
    st.view.scale = Math.max(0.002, Math.min(2, st.view.scale * f));
    const [wx2, wy2] = toWorld(sx, sy);
    st.view.x += wx - wx2; st.view.y += wy - wy2;
  }
  cv.addEventListener('wheel', (e) => { e.preventDefault(); zoomAt(e.offsetX, e.offsetY, Math.exp(-e.deltaY * 0.0015)); draw(); }, { passive: false });

  // right-click menu
  function showMenu(x, y, w) {
    const m = $('menu');
    const p = pick(...toScreen(w[0], w[1]));
    const items = [['Walk from here', () => openWalk({ at: w })], ['Look at it in 3D', () => open3d(false)]];
    if (p) {
      items.unshift(['Select', () => select(p)]);
      items.push(['Delete', () => { select(p); del(); }]);
      items.push(['Copy', () => { select(p); dup(); }]);
    }
    m.innerHTML = '';
    for (const [t, f] of items) { const b = document.createElement('button'); b.textContent = t; b.onclick = () => { hideMenu(); f(); }; m.appendChild(b); }
    m.style.left = Math.min(x, innerWidth - 200) + 'px'; m.style.top = Math.min(y, innerHeight - 200) + 'px'; m.classList.add('open');
  }
  function hideMenu() { $('menu').classList.remove('open'); }
  document.addEventListener('pointerdown', (e) => { if (!$('menu').contains(e.target) && e.target !== cv) hideMenu(); });

  // ---- keys ------------------------------------------------------------------------------------------------
  const keysDown = {};
  window.addEventListener('keydown', (e) => {
    if ($('overlay').classList.contains('open') || $('full').classList.contains('open')) return;
    const typing = /INPUT|TEXTAREA|SELECT/.test(document.activeElement && document.activeElement.tagName);
    if ((e.ctrlKey || e.metaKey) && e.code === 'KeyS') { e.preventDefault(); saveScript(); return; }
    if (typing) return;
    keysDown[e.code] = true;
    if ((e.ctrlKey || e.metaKey) && e.code === 'KeyZ') { e.preventDefault(); if (e.shiftKey) redo(); else undo(); return; }
    if ((e.ctrlKey || e.metaKey) && e.code === 'KeyY') { e.preventDefault(); redo(); return; }
    if ((e.ctrlKey || e.metaKey) && e.code === 'KeyD') { e.preventDefault(); dup(); return; }
    if (e.ctrlKey || e.metaKey || e.altKey) return;
    const t = TOOLS.find((x) => x[2] === e.key.toUpperCase());
    if (t) { setTool(t[0]); return; }
    if (e.code === 'Delete' || e.code === 'Backspace') { del(); return; }
    if (e.code === 'KeyF') { fit(); return; }
    if (e.code === 'Escape') { st.first = null; if (st.tool !== 'select') setTool('select'); else select(null); return; }
    if (e.code === 'Space') e.preventDefault();
    const arrows = { ArrowLeft: [-1, 0], ArrowRight: [1, 0], ArrowUp: [0, -1], ArrowDown: [0, 1] }[e.code];
    if (arrows && st.sel) { e.preventDefault(); shiftSel(arrows[0] * st.arg.grid, arrows[1] * st.arg.grid); }
  });
  window.addEventListener('keyup', (e) => { keysDown[e.code] = false; });

  function del() {
    if (!st.sel) return;
    const sel = st.sel;
    edit(() => { const l = listOf(sel.at); if (l) l.list.splice(l.i, 1); });
    st.sel = null; renderInspector(); draw();
  }
  function dup() {
    if (!st.sel || !['room', 'use', 'thing', 'switch', 'conn'].includes(st.sel.kind)) return;
    const sel = st.sel;
    edit((s) => {
      const l = listOf(sel.at), o = clone(l.list[l.i]);
      const renamed = {};
      const walk = (q) => { if (Array.isArray(q)) q.forEach(walk); else if (q && typeof q === 'object') { if (typeof q.id === 'string') { const n = uniq(q.id.replace(/\d+$/, '')); renamed[q.id] = n; q.id = n; } Object.values(q).forEach(walk); } };
      walk(o);
      if (sel.kind === 'room') shiftRoom(o, sel.at, 1024, 1024);
      else if (sel.kind === 'use') { if (Array.isArray(o.at)) o.at = shiftPt(o.at, 1024, 1024); else if (Array.isArray(o.center)) o.center = shiftPt(o.center, 1024, 1024); else { const b = st.res.compiler.templateBoxes[getAt(sel.at).id || autoUseId(sel.at)]; if (b) { o.at = [b[0] + 1024, b[1] + 1024]; for (const k of PLACE_KEYS) delete o[k]; } } }
      else if (Array.isArray(o.at)) o.at = shiftPt(o.at, 256, 256);
      if (!o.id && sel.kind === 'use') o.id = uniq(String(o.template).replace(/\s+/g, '_'));
      l.list.push(o);
      st.sel = Object.assign({}, sel, { at: sel.at.replace(/\[\d+\]$/, `[${l.list.length - 1}]`), sprite: undefined });
    });
  }

  // ---- panels ----------------------------------------------------------------------------------------------
  function showTab(side, id) {
    const tabs = document.querySelector(`.tabs[data-for=${side}]`);
    tabs.querySelectorAll('button').forEach((b) => b.classList.toggle('on', b.dataset.p === id));
    tabs.parentElement.querySelectorAll('.pane').forEach((p) => p.classList.toggle('on', p.id === id));
    if (id === 'pTex') renderTextures();
  }
  document.querySelectorAll('.tabs').forEach((t) => t.querySelectorAll('button').forEach((b) => b.onclick = () => showTab(t.dataset.for, b.dataset.p)));

  function renderAll() { renderStatus(); renderInspector(); renderLinks(); renderProblems(); renderScript(); draw(); }
  function renderStatus() {
    const e = st.problems.filter((p) => p.level === 'error').length, w = st.problems.filter((p) => p.level === 'warning').length, s = $('status');
    s.className = e ? 'err' : w ? 'warn' : 'ok';
    const sm = st.res && st.res.summary;
    s.textContent = e ? `${e} error${e > 1 ? 's' : ''}` : w ? `${w} warning${w > 1 ? 's' : ''}` : 'OK';
    s.title = sm && st.map ? `${sm.sectors} sectors, ${sm.walls} walls, ${sm.sprites} sprites · built in ${Math.round(st.buildMs)} ms` : '';
    $('bExport').disabled = !(st.res && st.res.map);
  }
  function renderProblems() {
    const el = $('pProblems');
    if (!st.problems.length) { el.innerHTML = '<p class="note">No problems. Caleb can play this map.</p>' + summaryHtml(); return; }
    el.innerHTML = summaryHtml() + st.problems.map((p, i) => `<div class="prob ${p.level}" data-i="${i}"><div>${esc(p.message)}</div>${p.at ? `<div class="at">${esc(p.at)}</div>` : ''}${p.hint ? `<div class="fix">fix: ${esc(p.hint)}</div>` : ''}</div>`).join('');
    el.querySelectorAll('.prob').forEach((d) => d.onclick = () => goTo(st.problems[+d.dataset.i].at));
  }
  function summaryHtml() {
    const s = st.res && st.res.summary, c = st.check && st.check.stats;
    if (!s || !st.map) return '';
    return `<p class="note">${s.sectors} sectors · ${s.walls} walls · ${s.sprites} sprites${c ? ` · reachable ${c.reachable}/${s.sectors} · ${c.weapons} weapons · ${c.monsters} monsters · ${s.secrets} secrets` : ''}</p>`;
  }
  // show what a problem is about
  function goTo(at) {
    if (!at) return;
    let p = null;
    const path = topPath(at);
    if (path) {
      const top = path.split('.')[0];
      p = top.startsWith('use[') ? { kind: 'use', at: top } : { kind: /connections|doors|openings|windows|corridors/.test(path) ? 'conn' : /things|items|monsters|weapons|decorations|starts/.test(path.split('.').pop()) ? 'thing' : /switches/.test(path.split('.').pop()) ? 'switch' : 'room', at: path };
    } else {
      const m = /^(?:door |window |opening )?(\S+)/.exec(at), c = st.res && st.res.compiler;
      const o = c && m && c.byId.get(m[1]);
      if (o && o.kind === 'room' && o.at) p = { kind: o.at.startsWith('use[') ? 'use' : 'room', at: topPath(o.at).split(o.at.startsWith('use[') ? '.' : '\u0000')[0] };
      else if (o && o.kind === 'conn') p = { kind: 'conn', at: topPath(o.at) };
      else if (o && o.kind === 'thing' && o.at) p = { kind: 'thing', at: topPath(o.at) };
      const sm = /sector (\d+)/.exec(at);
      if (!p && sm && st.imap && st.imap.sectors[+sm[1]]) { const ow = st.imap.sectors[+sm[1]].owner; if (ow) p = { kind: ow.conn ? 'conn' : 'room', at: topPath(ow.conn ? ow.conn.at : (ow.stepOf || ow).at) }; }
    }
    if (p && p.at) {
      select(p);
      const b = selBox() || (() => { const ss = [...selSectors()]; if (!ss.length) return null; const m = st.imap; let x0 = Infinity, y0 = Infinity, x1 = -Infinity, y1 = -Infinity; for (const s of ss) { const sec = m.sectors[s]; for (let k = sec.wallptr; k < sec.wallptr + sec.wallnum; k++) { x0 = Math.min(x0, m.walls[k].x); y0 = Math.min(y0, m.walls[k].y); x1 = Math.max(x1, m.walls[k].x); y1 = Math.max(y1, m.walls[k].y); } } return [x0, y0, x1, y1]; })();
      const sp = [...selSprites()][0];
      if (b) { st.view.x = (b[0] + b[2]) / 2; st.view.y = (b[1] + b[3]) / 2; } else if (sp != null) { st.view.x = st.imap.sprites[sp].x; st.view.y = st.imap.sprites[sp].y; }
      draw();
      showTab('right', 'pInspect');
    }
  }

  // the script as text
  function pretty(o) {
    return JSON.stringify(o, null, 2).replace(/\[\s+([^\[\]{}]*?)\s+\]/g, (m, inner) => (inner.length < 90 ? '[' + inner.replace(/\s*\n\s*/g, ' ') + ']' : m))
      .replace(/\{\s+("[^"{}\[\]]+": [^{}\[\]\n]+(?:,\s+"[^"{}\[\]]+": [^{}\[\]\n]+){0,5})\s+\}/g, (m, inner) => { const one = '{ ' + inner.replace(/\s*\n\s*/g, ' ') + ' }'; return one.length < 110 ? one : m; });
  }
  let scriptDirty = false;
  function renderScript() { if (scriptDirty || document.activeElement === $('script')) return; $('script').value = pretty(st.script); $('scriptMsg').textContent = ''; }
  $('script').oninput = () => { scriptDirty = true; $('scriptMsg').textContent = 'changed: Apply to build'; };
  $('bApply').onclick = () => {
    let s;
    try { s = JSON.parse($('script').value); } catch (e) { const m = /position (\d+)/.exec(e.message); let where = ''; if (m) { const before = $('script').value.slice(0, +m[1]); where = ` (line ${before.split('\n').length})`; $('script').focus(); $('script').setSelectionRange(+m[1], +m[1] + 1); } $('scriptMsg').textContent = 'Not valid JSON' + where + ': ' + e.message; return; }
    scriptDirty = false;
    edit((sc) => { for (const k of Object.keys(sc)) delete sc[k]; Object.assign(sc, s); });
    $('scriptMsg').textContent = 'built';
  };
  $('bFormat').onclick = () => { try { $('script').value = pretty(JSON.parse($('script').value)); } catch (e) { $('scriptMsg').textContent = 'Not valid JSON: ' + e.message; } };

  // ---- the Add panel: templates, room shapes, things -----------------------------------------------------
  function renderAdd() {
    const el = $('pAdd');
    const groups = {};
    for (const t of TP.list()) (groups[t.group] = groups[t.group] || []).push(t);
    const thingGroups = {};
    for (const t of B.THINGS) if (t.group !== 'Marker' && t.group !== 'Generator' && t.group !== 'Sound') (thingGroups[t.group] = thingGroups[t.group] || []).push(t);
    el.innerHTML = `<input class="search" id="addQ" placeholder="Search templates and things…">
      <h3>Templates</h3><div id="addTpl"></div><h3>Things</h3><div id="addThings"></div>
      <datalist id="dlThings">${B.THINGS.map((t) => `<option value="${esc(t.name)}">`).join('')}</datalist>
      <datalist id="dlTex">${T.LIST.map((t) => `<option value="${esc(t[0])}">${esc(t[3])}</option>`).join('')}</datalist>
      <datalist id="dlIds"></datalist>
      <datalist id="dlAmb">${window.MSSounds.search('', 'ambient').map((t) => `<option value="${esc(t.name)}">${esc(t.description)}</option>`).join('')}</datalist>`;
    const fill = () => {
      const q = $('addQ').value.toLowerCase().split(/\s+/).filter(Boolean);
      const hit = (s) => q.every((w) => s.toLowerCase().includes(w));
      $('addTpl').innerHTML = Object.entries(groups).map(([g, list]) => {
        const items = list.filter((t) => hit([t.name, t.group, t.desc, ...t.aliases].join(' ')));
        return items.length ? `<div class="grp">${esc(g)}</div><div class="list">${items.map((t) => `<div class="item${st.tool === 'template' && st.arg.template === t.name ? ' on' : ''}" data-tpl="${esc(t.name)}"><div class="n">${esc(t.name)}</div><div class="d">${esc(t.desc)}</div></div>`).join('')}</div>` : '';
      }).join('');
      $('addThings').innerHTML = Object.entries(thingGroups).map(([g, list]) => {
        const items = list.filter((t) => hit([t.name, ...t.names, g].join(' ')));
        return items.length ? `<div class="grp">${esc(g)}</div><div class="list" style="flex-direction:row;flex-wrap:wrap">${items.map((t) => `<button data-thing="${esc(t.name)}" class="${st.tool === 'thing' && st.arg.thing === t.name ? 'on' : ''}" style="border-left:3px solid ${THING_COLORS[g] || '#8a7a70'}">${esc(t.name)}</button>`).join('')}</div>` : '';
      }).join('');
      el.querySelectorAll('[data-tpl]').forEach((d) => d.onclick = () => { st.arg.template = d.dataset.tpl; setTool('template'); fill(); });
      el.querySelectorAll('[data-thing]').forEach((d) => d.onclick = () => { st.arg.thing = d.dataset.thing; setTool('thing'); fill(); });
    };
    $('addQ').oninput = fill;
    fill();
    renderAdd.fill = fill;
  }

  // textures: names, kinds, and pictures once the game files are loaded
  function texSwatch(n, size) {
    const c = document.createElement('canvas'); c.width = c.height = size || 48;
    const g = c.getContext('2d');
    const img = GF && GF.ready() ? GF.tileImage(n, 64) : null;
    if (img) { const t = document.createElement('canvas'); t.width = img.width; t.height = img.height; t.getContext('2d').putImageData(img, 0, 0); g.imageSmoothingEnabled = false; const s = Math.min(c.width / img.width, c.height / img.height); g.drawImage(t, (c.width - img.width * s) / 2, (c.height - img.height * s) / 2, img.width * s, img.height * s); }
    else { const h = (n * 2654435761) >>> 0; g.fillStyle = `hsl(${h % 360} ${25 + (h >> 9) % 30}% 35%)`; g.fillRect(0, 0, c.width, c.height); g.fillStyle = '#fff8'; g.font = '11px system-ui'; g.fillText(n, 3, c.height - 4); }
    return c;
  }
  // three views: the named textures, every tile of the ART files, and the game's animations (SEQ, QAV)
  let texMode = 'named';
  function renderTextures() {
    const el = $('pTex');
    if (!el.dataset.ready) {
      el.dataset.ready = 1;
      el.innerHTML = `<div class="btns" id="texModes"><button data-m="named" class="on">Textures</button><button data-m="tiles">All tiles</button><button data-m="anims">Animations</button><button data-m="sounds">Sounds</button></div>
        <input class="search" id="texQ" placeholder="red brick, wood floor, grass, metal door…"><div class="note" id="texNote"></div><canvas id="animCv" width="256" height="200" style="display:none;width:100%;background:#000;border-radius:6px;image-rendering:pixelated"></canvas><div class="list" id="texList"></div>`;
      $('texQ').oninput = () => renderTextures();
      el.querySelectorAll('#texModes button').forEach((b) => b.onclick = () => { texMode = b.dataset.m; el.querySelectorAll('#texModes button').forEach((x) => x.classList.toggle('on', x === b)); $('texQ').value = ''; $('texQ').placeholder = { named: 'red brick, wood floor, grass, metal door…', tiles: 'a tile number or a range: 1200-1300', anims: 'zombie, cultist, 4352, qav 55…', sounds: 'rain, stone door, thunder, latch… (or an ID)' }[texMode]; stopAnim(); renderTextures(); });
    }
    if (texMode === 'tiles') { renderAllTiles(); return; }
    if (texMode === 'anims') { renderAnims(); return; }
    if (texMode === 'sounds') { renderSounds(); return; }
    $('animCv').style.display = 'none';
    $('texNote').textContent = (st.texPick ? `Pick a texture for ${st.texPick.what}. ` : '') + (GF && GF.ready() ? '' : 'Load your game files (top right) to see the pictures.');
    const q = $('texQ').value.trim();
    const list = (q ? T.search(q) : T.LIST.map(([name, tile, cat, desc]) => ({ name, tile, cat, desc }))).slice(0, 300);
    const box = $('texList'); box.innerHTML = '';
    for (const t of list) {
      const d = document.createElement('div'); d.className = 'item tex';
      d.appendChild(texSwatch(t.tile));
      const info = document.createElement('div'); info.innerHTML = `<div class="n">${esc(t.name)} <span class="d">${t.tile}</span></div><div class="d">${esc(t.cat)} · ${esc(t.desc)}</div>`;
      d.appendChild(info);
      d.onclick = () => { if (st.texPick) { const f = st.texPick.set; st.texPick = null; f(t.name); renderTextures(); } else { navigator.clipboard && navigator.clipboard.writeText(t.name); toast(`"${t.name}" copied (tile ${t.tile})`); } };
      box.appendChild(d);
    }
  }

  function renderAllTiles() {
    const box = $('texList'); box.innerHTML = '';
    $('animCv').style.display = 'none';
    if (!(GF && GF.ready())) { $('texNote').textContent = 'Load your game files (top right): this lists every tile in them.'; return; }
    const q = $('texQ').value.trim(), m = /^(\d+)\s*(?:-\s*(\d+))?$/.exec(q), max = GF.maxTile();
    let a = m ? +m[1] : 0, b = m ? (m[2] ? +m[2] : a + 199) : 199;
    b = Math.min(b, a + 399, max);
    $('texNote').textContent = `Tiles ${a}–${b} of ${max} (type a number or a range). Click one to copy its number.`;
    const grid = document.createElement('div'); grid.style.cssText = 'display:grid;grid-template-columns:repeat(4,1fr);gap:4px';
    for (let n = a; n <= b; n++) {
      const t = GF.tile(n); if (!t) continue;
      const d = document.createElement('div'); d.className = 'item'; d.style.cssText = 'padding:3px;text-align:center';
      const c = texSwatch(n, 56); c.style.cssText = 'width:100%;aspect-ratio:1;image-rendering:pixelated'; d.appendChild(c);
      const l = document.createElement('div'); l.className = 'd'; l.textContent = `${n} · ${t.w}×${t.h}`; d.appendChild(l);
      d.title = (T.nameOf(n) !== String(n) ? T.nameOf(n) + ' · ' : '') + `tile ${n}, ${t.w}×${t.h}` + (((t.picanm >>> 28) & 7) ? `, ${((t.picanm >>> 28) & 7) === 1 ? 5 : 8} directions` : '') + ((t.picanm & 63) ? `, ${(t.picanm & 63) + 1} frames` : '');
      d.onclick = () => { if (st.texPick) { const f = st.texPick.set; st.texPick = null; f(String(n)); } else { navigator.clipboard && navigator.clipboard.writeText(String(n)); toast(`tile ${n} copied`); } };
      grid.appendChild(d);
    }
    box.appendChild(grid);
  }
  // animations: a monster's SEQs by name, or any SEQ / QAV by number; click plays it above
  const SEQ_NAMES = { 4096: 'tommy cultist', 11520: 'shotgun cultist', 4352: 'axe zombie', 4608: 'butcher', 4864: 'gargoyle', 5120: 'stone gargoyle', 11008: 'flesh statue', 11264: 'stone statue', 5376: 'phantasm', 5632: 'hell hound', 5888: 'hand', 6144: 'brown spider', 6400: 'red spider', 6656: 'black spider', 6912: 'mother spider', 7168: 'gill beast', 7424: 'eel', 7680: 'bat', 7936: 'rat', 8192: 'green pod', 8448: 'green tentacle', 8704: 'fire pod', 8960: 'fire tentacle', 9728: 'cerberus', 9984: 'cerberus (one head)', 10240: 'tchernobog', 12544: 'innocent', 12800: 'tesla cultist', 13056: 'tnt cultist', 13312: 'beast cultist', 13568: 'tiny caleb', 10752: 'beast' };
  const QAV_NAMES = { 1: 'pitchfork', 42: 'flare gun', 50: 'shotgun up', 51: 'shotgun (empty)', 52: 'shotgun', 53: 'shotgun (one barrel)', 54: 'shotgun fire one', 55: 'shotgun fire both', 60: 'shotgun (akimbo)', 65: 'tommy gun', 70: 'tommy gun (akimbo)', 75: 'tesla', 90: 'napalm', 94: 'voodoo', 101: 'life leech', 112: 'spray can', 27: 'dynamite', 9: 'pitchfork idle' };
  const seqName = (id) => { let best = null; for (const k of Object.keys(SEQ_NAMES)) if (+k <= id && id < +k + 32 && (!best || +k > best)) best = +k; return best !== null ? `${SEQ_NAMES[best]} +${id - best}` : ''; };
  let animStop = null;
  function stopAnim() { if (animStop) { animStop(); animStop = null; } }
  function playAnim(kind, id) {
    stopAnim();
    const cv = $('animCv'); cv.style.display = 'block';
    const g = cv.getContext('2d'); g.imageSmoothingEnabled = false;
    const cache = new Map(), tcv = (n) => { if (!cache.has(n)) { const img = GF.tileImage(n); let c = null; if (img) { c = document.createElement('canvas'); c.width = img.width; c.height = img.height; c.getContext('2d').putImageData(img, 0, 0); } cache.set(n, c); } return cache.get(n); };
    const t0 = performance.now(); let raf = 0, alive = true;
    const step = () => {
      if (!alive) return;
      const ticks = ((performance.now() - t0) / 1000) * 120;
      g.fillStyle = '#000'; g.fillRect(0, 0, cv.width, cv.height);
      g.fillStyle = '#888'; g.font = '11px system-ui';
      if (kind === 'SEQ') {
        const q = GF.seq(id); if (!q) return;
        const fi = Math.floor(ticks / q.ticksPerFrame) % q.frames.length, f = q.frames[fi], c = tcv(f.tile), t = GF.tile(f.tile);
        if (c && t) { const sc = Math.min(3, 170 / Math.max(t.w, t.h)); g.save(); g.translate(cv.width / 2, cv.height - 14); if (f.xflip) g.scale(-1, 1); g.drawImage(c, -t.w * sc / 2, -t.h * sc, t.w * sc, t.h * sc); g.restore(); }
        g.fillText(`SEQ ${id} · frame ${fi + 1}/${q.frames.length} · tile ${f.tile} · ${q.ticksPerFrame} ticks${f.trigger ? ' · trigger' : ''}`, 6, 12);
      } else {
        const q = GF.qav(id); if (!q) return;
        const len = Math.max(q.duration, q.frames.length * q.ticksPerFrame), fi = Math.min(q.frames.length - 1, Math.floor((ticks % len) / q.ticksPerFrame)), fr = q.frames[fi], sc = cv.height / 200, ox = (cv.width - 320 * sc) / 2;
        for (const tl of fr.tiles) {
          const t = GF.tile(tl.picnum), c = tcv(tl.picnum); if (!t || !c) continue;
          const z = (tl.z || 65536) / 65536, pa = t.picanm | 0, xo = tl.stat & 16 ? 0 : ((pa << 16) >> 24) + (t.w >> 1), yo = tl.stat & 16 ? 0 : ((pa << 8) >> 24) + (t.h >> 1);
          g.globalAlpha = tl.stat & 1 ? 0.66 : 1;
          g.drawImage(c, ox + (160 + tl.x - xo * z) * sc, (220 - 20 + tl.y - yo * z) * sc, t.w * z * sc, t.h * z * sc);
        }
        g.globalAlpha = 1; g.fillText(`QAV ${id} · frame ${fi + 1}/${q.frames.length}`, 6, 12);
      }
      raf = requestAnimationFrame(step);
    };
    step();
    animStop = () => { alive = false; cancelAnimationFrame(raf); };
  }
  // the sound list (data/blood_map_sounds.json): what each sound is and what it is for; ▶ plays it with SOUNDS.RFF
  let sndKind = '';
  function renderSounds() {
    $('animCv').style.display = 'none';
    const box = $('texList'); box.innerHTML = '';
    const S = window.MSSounds, A = window.MSAudio;
    const kinds = document.createElement('div'); kinds.className = 'btns';
    for (const [k, n] of [['', 'all'], ['ambient', 'ambience'], ['moving', 'door/lift moving'], ['stop', 'door/lift stop'], ['switch', 'switch'], ['effect', 'effects'], ['voice', 'voices']]) {
      const b = document.createElement('button'); b.textContent = n; b.className = sndKind === k ? 'on' : ''; b.onclick = () => { sndKind = k; renderSounds(); }; kinds.appendChild(b);
    }
    box.appendChild(kinds);
    const list = S.search($('texQ').value, sndKind || null);
    $('texNote').textContent = `${list.length} sounds. ` + (A && A.ready() ? '▶ plays one. ' : 'Load SOUNDS.RFF (Game files) to hear them. ') + 'Click a name to copy it: scripts take names, IDs or words.';
    for (const t of list.slice(0, 300)) {
      const d = document.createElement('div'); d.className = 'item'; d.style.cssText = 'display:grid;grid-template-columns:auto 1fr;gap:8px;align-items:start';
      const b = document.createElement('button'); b.textContent = '▶'; b.disabled = !(A && A.has(t.id)); b.title = 'Play';
      b.onclick = (e) => { e.stopPropagation(); if (renderSounds.h) renderSounds.h.stop(); renderSounds.h = A.play(t.id, { volume: 0.8 }); };
      const info = document.createElement('div');
      info.innerHTML = `<div class="n">${esc(t.name)} <span class="d">${t.id} · ${t.seconds}s${t.loops ? ' · loops' : ''}${t.confidence !== 'high' ? ' · ' + t.confidence + ' confidence' : ''}</span></div><div class="d">${esc(t.description)}${t.transcript ? ' <i>"' + esc(t.transcript) + '"</i>' : ''}</div><div class="d" style="opacity:.7">${esc(t.category)}</div>`;
      d.append(b, info);
      d.onclick = () => { navigator.clipboard && navigator.clipboard.writeText(t.name); toast(`"${t.name}" copied (sound ${t.id})`); };
      box.appendChild(d);
    }
  }
  function renderAnims() {
    const box = $('texList'); box.innerHTML = '';
    if (!(GF && GF.ready() && GF.seqIds && GF.seqIds().length)) { $('animCv').style.display = 'none'; $('texNote').textContent = 'Load your game files (BLOOD.RFF and the ART files, top right) to see the animations.'; return; }
    const q = $('texQ').value.trim().toLowerCase();
    const items = [];
    for (const id of GF.seqIds()) items.push(['SEQ', id, seqName(id)]);
    for (const id of GF.qavIds()) items.push(['QAV', id, QAV_NAMES[id] || '']);
    const hit = items.filter(([k, id, n]) => !q || (k + ' ' + id + ' ' + n).toLowerCase().includes(q.replace(/^qav\s*/, 'qav ').replace(/^seq\s*/, 'seq ')) || String(id) === q);
    $('texNote').textContent = `${GF.seqIds().length} SEQ (monsters, things, effects) and ${GF.qavIds().length} QAV (weapons in Caleb's hands). Click one to play it.`;
    for (const [k, id, n] of hit.slice(0, 300)) {
      const d = document.createElement('div'); d.className = 'item'; d.innerHTML = `<span class="n">${k} ${id}</span> <span class="d">${esc(n)}${k === 'SEQ' && GF.seq(id) ? ' · ' + GF.seq(id).frames.length + ' frames' : k === 'QAV' && GF.qav(id) ? ' · ' + GF.qav(id).frames.length + ' frames' : ''}</span>`;
      d.onclick = () => { box.querySelectorAll('.item.on').forEach((x) => x.classList.remove('on')); d.classList.add('on'); playAnim(k, id); };
      box.appendChild(d);
    }
  }

  // ---- the inspector -------------------------------------------------------------------------------------
  function renderInspector() {
    const el = $('pInspect');
    el.innerHTML = '';
    const s = st.script;
    if (!st.sel) { el.appendChild(mapForm(s)); return; }
    const o = getAt(st.sel.at);
    if (!o) { st.sel = null; el.appendChild(mapForm(s)); return; }
    const head = document.createElement('div');
    const what = { room: 'Room', use: 'Template', conn: 'Door / opening', thing: 'Thing', switch: 'Switch' }[st.sel.kind];
    head.innerHTML = `<h3>${what} <span style="text-transform:none;color:var(--text)">${esc(o.id || o.thing || o.template || '')}</span></h3><div class="btns"><button id="iDel">Delete</button><button id="iDup">Copy</button><button id="iWalk">Walk from here</button></div>`;
    el.appendChild(head);
    $('iDel').onclick = del; $('iDup').onclick = dup;
    $('iWalk').onclick = () => { const b = selBox(); const sp = [...selSprites()][0]; const p = b ? [(b[0] + b[2]) / 2, (b[1] + b[3]) / 2] : sp != null ? [st.imap.sprites[sp].x, st.imap.sprites[sp].y] : null; if (p) openWalk({ at: p }); };
    const form = { room: roomForm, use: useForm, conn: connForm, thing: thingForm, switch: switchForm }[st.sel.kind];
    if (form) el.appendChild(form(o, st.sel.at));
    // links that involve it
    const id = o.id;
    if (id) {
      const rel = (s.links || []).filter((l) => String(l.when || '').split(/\s+/).includes(String(id)) || [].concat(l.target).includes(id));
      if (rel.length) { const d = document.createElement('div'); d.innerHTML = '<h3>Links</h3>' + rel.map((l) => `<div class="note">when <b>${esc(l.when)}</b> → ${esc(l.do || 'on')} <b>${esc([].concat(l.target).join(', '))}</b></div>`).join(''); el.appendChild(d); }
    }
    // everything else as JSON
    const raw = document.createElement('details');
    raw.innerHTML = `<summary class="note" style="cursor:pointer;margin-top:10px">Edit as JSON (all options)</summary><textarea class="json" style="height:220px;min-height:0">${esc(pretty(o))}</textarea><div class="btns"><button class="primary">Apply</button><span class="note"></span></div>`;
    raw.querySelector('button').onclick = () => {
      let v; try { v = JSON.parse(raw.querySelector('textarea').value); } catch (e) { raw.querySelector('.note').textContent = 'Not valid JSON: ' + e.message; return; }
      const at = st.sel.at;
      edit(() => { const l = listOf(at); l.list[l.i] = v; }, true);
    };
    el.appendChild(raw);
  }
  // little form builder: rows that change one key of the object at a path
  function Form(at) {
    const root = document.createElement('div');
    const setKey = (key, v) => edit(() => { const o = at ? getAt(at) : st.script; if (!o) return; if (v === undefined || v === '' || v === null || (typeof v === 'number' && isNaN(v))) delete o[key]; else o[key] = v; }, true);
    const cur = (key) => { const o = at ? getAt(at) : st.script; return o ? o[key] : undefined; };
    const row = (label, inner, title) => { const d = document.createElement('div'); d.className = 'row'; d.innerHTML = `<label${title ? ` title="${esc(title)}"` : ''}>${esc(label)}</label>`; d.appendChild(inner); root.appendChild(d); return d; };
    const api = {
      root, setKey, cur,
      text(key, label, o) {
        o = o || {};
        const i = document.createElement('input'); i.type = 'text'; i.value = cur(key) == null ? '' : (Array.isArray(cur(key)) ? cur(key).join(', ') : cur(key)); if (o.list) i.setAttribute('list', o.list); if (o.ph) i.placeholder = o.ph;
        i.onchange = () => { let v = i.value.trim(); if (o.rename && v && v !== cur(key)) { rename(cur(key), v); return; } setKey(key, o.array ? (v ? v.split(/\s*,\s*/) : undefined) : v || undefined); };
        row(label, i, o.title); return i;
      },
      num(key, label, o) {
        o = o || {};
        const i = document.createElement('input'); i.type = 'number'; i.step = o.step || 'any'; const v = cur(key); i.value = typeof v === 'number' ? v : ''; if (o.ph != null) i.placeholder = o.ph;
        i.onchange = () => setKey(key, i.value === '' ? undefined : +i.value);
        row(label, i, o.title); return i;
      },
      check(key, label, o) {
        o = o || {};
        const i = document.createElement('input'); i.type = 'checkbox'; i.checked = o.get ? o.get(cur(key)) : !!cur(key);
        i.onchange = () => setKey(key, o.set ? o.set(i.checked) : (i.checked ? true : undefined));
        row(label, i, o.title); return i;
      },
      select(key, label, list, o) {
        o = o || {};
        const s = document.createElement('select');
        const v = cur(key);
        s.innerHTML = list.map((x) => { const [val, txt] = Array.isArray(x) ? x : [x, x]; return `<option value="${esc(val)}"${String(val) === String(v == null ? '' : v) ? ' selected' : ''}>${esc(txt)}</option>`; }).join('');
        s.onchange = () => setKey(key, o.num ? (s.value === '' ? undefined : +s.value) : s.value || undefined);
        row(label, s, o.title); return s;
      },
      pair(key, label) {
        const d = document.createElement('div'); d.className = 'pair';
        const v = cur(key) || [];
        const n = Array.isArray(v) ? v.length : 0;
        const ins = Array.from({ length: Math.max(2, n) }, (_, k) => { const i = document.createElement('input'); i.type = 'number'; i.value = v[k] != null ? v[k] : ''; d.appendChild(i); return i; });
        const apply = () => { const vals = ins.map((i) => i.value === '' ? null : +i.value); setKey(key, vals.every((x) => x === null) ? undefined : vals.map((x) => x || 0)); };
        ins.forEach((i) => i.onchange = apply);
        row(label, d); return d;
      },
      tex(key, label, obj) {
        // a texture key inside "tex": {...}
        const d = document.createElement('div'); d.style.cssText = 'display:flex;gap:4px;align-items:center';
        const o = cur('tex') || {};
        const v = o[key] != null ? o[key] : '';
        const sw = texSwatch(T.tile(v) != null ? T.tile(v) : (+v || 0), 28); sw.style.cssText = 'width:28px;height:28px;border-radius:3px;flex:none';
        const i = document.createElement('input'); i.type = 'text'; i.value = v; i.setAttribute('list', 'dlTex'); i.placeholder = 'from the theme'; i.style.flex = '1';
        const b = document.createElement('button'); b.textContent = '…'; b.title = 'Pick from the textures';
        const set = (val) => edit(() => { const ob = at ? getAt(at) : st.script; const t = Object.assign({}, ob.tex || {}); if (val === '' || val == null) delete t[key]; else t[key] = /^\d+$/.test(val) ? +val : val; if (Object.keys(t).length) ob.tex = t; else delete ob.tex; }, true);
        i.onchange = () => set(i.value.trim());
        b.onclick = () => { st.texPick = { what: label.toLowerCase(), set }; showTab('left', 'pTex'); };
        d.append(sw, i, b); row(label, d); return d;
      },
      note(t) { const p = document.createElement('p'); p.className = 'note'; p.innerHTML = t; root.appendChild(p); },
      h(t) { const h = document.createElement('h3'); h.textContent = t; root.appendChild(h); },
      sub(key, label, fields) {
        // an object option like "lift": {...}: a checkbox, then its fields
        const on = !!cur(key);
        const c = document.createElement('input'); c.type = 'checkbox'; c.checked = on;
        c.onchange = () => setKey(key, c.checked ? fields.make() : undefined);
        row(label, c);
        if (on && typeof cur(key) === 'object') for (const [k, l, kind, list] of fields.keys) {
          const val = cur(key)[k];
          let inp;
          if (kind === 'bool') { inp = document.createElement('input'); inp.type = 'checkbox'; inp.checked = val === undefined ? !!list : !!val; }
          else if (kind === 'select') { inp = document.createElement('select'); inp.innerHTML = list.map((x) => `<option${String(x) === String(val) ? ' selected' : ''}>${esc(x)}</option>`).join(''); }
          else { inp = document.createElement('input'); inp.type = kind === 'num' ? 'number' : 'text'; inp.value = val == null ? '' : val; if (kind === 'id') inp.setAttribute('list', 'dlIds'); }
          inp.onchange = () => edit(() => { const ob = getAt(at); const sub = Object.assign({}, ob[key]); const nv = kind === 'bool' ? inp.checked : kind === 'num' ? (inp.value === '' ? undefined : +inp.value) : inp.value || undefined; if (nv === undefined) delete sub[k]; else sub[k] = nv; ob[key] = sub; }, true);
          const r = row('  ' + l, inp); r.firstChild.style.paddingLeft = '12px';
        }
      },
    };
    return api;
  }
  // a new id everywhere the old one is used
  function rename(from, to) {
    if (!from) return;
    if (ids().has(to)) { toast(`"${to}" is already used`); renderInspector(); return; }
    const word = new RegExp(`(^|[\\s,])${String(from).replace(/[.*+?^${}()|[\]\\]/g, '\\$&')}(?=$|[\\s,])`, 'g');
    edit((s) => {
      const walk = (o, key) => {
        if (Array.isArray(o)) return o.map((x) => walk(x, key));
        if (o && typeof o === 'object') { for (const k of Object.keys(o)) o[k] = walk(o[k], k); return o; }
        if (typeof o === 'string') {
          if (o === from) return to;
          if (o.startsWith(from + '.')) return to + o.slice(from.length);
          if (['when', 'on', 'if'].includes(key)) return o.replace(word, `$1${to}`);
        }
        return o;
      };
      walk(s);
    }, true);
  }
  const THEMES = () => Object.keys(T.THEMES).filter((t) => t !== 'default');
  function mapForm(s) {
    const f = Form(null);
    f.h('Map');
    f.text('name', 'file name', { title: 'up to 8 letters are used for the .MAP' });
    f.text('title', 'title');
    f.select('mode', 'mode', [['bloodbath', 'bloodbath'], ['single', 'single player'], ['coop', 'co-op']]);
    f.select('theme', 'theme', THEMES());
    f.num('light', 'light', { ph: 0, title: '0 bright … 30 dark' });
    f.text('sky', 'sky', { list: 'dlTex', ph: 'from the theme' });
    f.num('room_height', 'room height', { ph: 2048 });
    f.note('Nothing selected. Click a room, door or thing on the map, or pick a tool above. <kbd>?</kbd> shows the keys.');
    return f.root;
  }
  const FLICKER = ['', 'flicker', 'torch', 'candle', 'strobe', 'pulse', 'blink', 'fire', 'storm', 'search'];
  const DIRS = ['north', 'east', 'south', 'west'];
  function roomForm(o, at) {
    const f = Form(at);
    f.text('id', 'id', { rename: true });
    if (Array.isArray(o.rect)) f.pair('rect', 'rect x1 y1 x2 y2');
    else if (Array.isArray(o.size)) f.pair('size', 'size');
    f.h('Heights');
    f.num('floor', 'floor', { title: 'absolute floor height (0 = ground)' });
    f.num('raise', 'raise', { title: 'floor higher than the room it is in' });
    f.num('sink', 'sink', { title: 'floor lower than the room it is in' });
    f.num('height', 'height', { title: 'floor to ceiling' });
    f.check('sky', 'open sky');
    f.num('walls', 'wall thickness', { title: 'a solid wall around it: makes a building you see from outside (128)' });
    f.check('solid', 'solid block');
    f.h('Look');
    f.select('theme', 'theme', [['', '(as around it)'], ...THEMES()]);
    f.tex('wall', 'Wall'); f.tex('floor', 'Floor'); f.tex('ceiling', 'Ceiling');
    if (o.walls) f.tex('outside', 'Outside');
    f.num('light', 'light', { title: '0 bright … 30 dark' });
    f.select('flicker', 'light effect', FLICKER.map((x) => [x, x || 'none']));
    f.h('What it does');
    f.sub('lift', 'lift', { make: () => ({ to: 1024 }), keys: [['to', 'up to', 'num'], ['wait', 'waits (s)', 'num'], ['speed', 'takes (s)', 'num'], ['use', 'use moves it', 'bool', true], ['start', 'starts', 'select', ['down', 'up']]] });
    f.select('liquid', 'liquid', [['', 'none'], 'water', 'lava', 'blood', 'slime']);
    f.check('secret', 'secret');
    f.select('exit', 'exit', [['', 'no'], ['true', 'level exit'], ['secret', 'secret exit']]);
    const ex = f.root.querySelectorAll('select'); const exSel = ex[ex.length - 1];
    exSel.value = o.exit === true ? 'true' : o.exit || ''; exSel.onchange = () => f.setKey('exit', exSel.value === 'true' ? true : exSel.value || undefined);
    f.text('teleport', 'teleports to', { list: 'dlIds', ph: 'a room id' });
    if (typeof o.ambient !== 'object') f.text('ambient', 'ambience', { list: 'dlAmb', ph: 'rain, wind, crickets, drip…', title: 'a looping sound in and around the room: words, a name or an ID (Textures → Sounds lists them)' });
    f.sub('slope', 'slope', { make: () => ({ dir: 'east', rise: 512 }), keys: [['dir', 'rises to', 'select', DIRS], ['rise', 'by', 'num']] });
    f.sub('stairs', 'stairs', { make: () => ({ dir: 'north', rise: 1024 }), keys: [['dir', 'go up to', 'select', DIRS], ['rise', 'by', 'num'], ['count', 'steps', 'num']] });
    if (o.water || o.lava) f.note('Uses "water"/"lava": true; change it in JSON below.');
    fillIds();
    return f.root;
  }
  function useForm(o, at) {
    const f = Form(at);
    const name = (TP.get(o.template) || {}).name;
    const def = TP.list().find((q) => q.name === name);
    f.note(def ? esc(def.desc) : 'unknown template');
    f.text('id', 'id', { rename: true });
    if (def && !def.free) {
      f.select('facing', 'door faces', ['', 'south', 'west', 'north', 'east'].map((x) => [x, x || 'south']));
      if (Array.isArray(o.at)) f.pair('at', 'at (NW corner)'); else if (Array.isArray(o.center)) f.pair('center', 'center');
      f.text('in', 'in room', { list: 'dlIds' });
    }
    if (def) {
      f.h('Options');
      for (const [k, v] of Object.entries(def.options)) {
        const d = v.default;
        if (typeof d === 'boolean') f.check(k, k, { title: v.what, get: (x) => (x === undefined ? d : !!x), set: (c) => (c === d ? undefined : c) });
        else if (typeof d === 'number') f.num(k, k, { ph: d, title: v.what });
        else if (Array.isArray(d)) { if (d.every((x) => typeof x === 'number')) f.pair(k, k); else f.text(k, k, { array: true, ph: d.join(', '), title: v.what }); }
        else if (k === 'theme') f.select(k, k, [['', '(default)'], ...THEMES()]);
        else if (k === 'rooms') f.text(k, k, { array: true, title: v.what });
        else f.text(k, k, { ph: d == null ? '' : String(d), title: v.what, list: /loot|weapon|monster|thing/.test(k) ? 'dlThings' : /outside|room/.test(k) ? 'dlIds' : null });
      }
      if (def.free && o.rooms === undefined) f.text('rooms', 'rooms', { array: true, ph: 'room ids' });
      const parts = partsOf(o, at);
      if (parts.length) f.note('Its rooms: ' + parts.map((p) => `<code>${esc(p)}</code>`).join(', '));
    }
    fillIds();
    return f.root;
  }
  function partsOf(o, at) { const id = o.id || autoUseId(at); const out = []; if (st.res) for (const k of st.res.compiler.byId.keys()) if (k.startsWith(id + '.') && st.res.compiler.byId.get(k).kind === 'room') out.push(k); return out; }
  function connForm(o, at) {
    const f = Form(at);
    f.text('id', 'id', { rename: true });
    f.select('type', 'type', ['door', 'opening', 'window', 'secret door', 'corridor']);
    f.text('between', 'between', { array: true, list: 'dlIds' });
    f.num('width', 'width', { ph: o.type === 'window' ? 512 : o.type === 'corridor' ? 768 : 1024 });
    f.num('height', 'height');
    if (o.type !== 'opening' && o.type !== 'window' && o.type !== 'corridor') {
      f.select('key', 'needs key', [['', 'none'], ...Object.keys(B.KEYS)]);
      f.check('locked', 'locked (only a link opens it)');
      f.check('use', 'opens when used', { get: (v) => v !== false, set: (c) => (c ? undefined : false) });
      f.check('open', 'starts open');
      f.num('close_after', 'closes after (s)');
      f.num('speed', 'opens in (s)', { ph: 1 });
      f.select('sound', 'sound', [['', '(default)'], ...Object.keys(B.SOUNDS)]);
      f.text('tex', 'door texture', { list: 'dlTex' });
    }
    if (o.type === 'window') { f.num('sill', 'sill', { ph: 768 }); f.check('bars', 'bars'); }
    f.select('align', 'where', [['', 'middle'], ['start', 'start (north/west)'], ['end', 'end (south/east)']]);
    f.num('offset', 'offset');
    fillIds();
    return f.root;
  }
  function thingForm(o, at) {
    const f = Form(at);
    const key = ['thing', 'monster', 'item', 'weapon', 'ammo', 'decoration', 'enemy', 'light', 'start', 'name', 'what'].find((k) => o[k] !== undefined) || 'thing';
    f.text(key, 'thing', { list: 'dlThings' });
    f.text('id', 'id', { rename: !!o.id, title: 'needed when a link uses it' });
    f.text('room', 'room', { list: 'dlIds' });
    if (Array.isArray(o.at)) f.pair('at', 'at'); else f.select('spot', 'spot', ['', 'center', 'north', 'south', 'east', 'west', 'ne', 'nw', 'se', 'sw', 'random'].map((x) => [x, x || 'center']));
    f.num('count', 'how many', { ph: 1 });
    f.select('facing', 'facing', ['', 'north', 'east', 'south', 'west', 'ne', 'nw', 'se', 'sw', 'center'].map((x) => [x, x || '(the room\'s middle)']));
    const d = B.thing(o[key]);
    if (d && d.dude) { f.check('ambush', 'ambush'); f.check('deaf', 'deaf'); f.check('guard', 'stays put'); f.num('health', 'health'); }
    if (d && d.type === 18) f.text('spawns', 'spawns', { list: 'dlThings' });
    f.num('skill', 'from skill', { title: '1-5: appears from that difficulty up' });
    f.text('only', 'only in', { array: true, ph: 'single, bloodbath, coop' });
    f.num('height', 'above floor');
    fillIds();
    return f.root;
  }
  function switchForm(o, at) {
    const f = Form(at);
    f.text('id', 'id', { rename: true });
    f.text('room', 'room', { list: 'dlIds' });
    f.select('kind', 'kind', ['switch', 'button', 'once']);
    f.select('look', 'look', Object.keys(B.SWITCH_LOOKS));
    f.select('wall', 'on wall', ['', 'north', 'east', 'south', 'west'].map((x) => [x, x || 'nearest']));
    f.num('height', 'height', { ph: 907, title: 'the centre, above the floor; at Caleb\'s eye (907) he can press it' });
    f.select('key', 'needs key', [['', 'none'], ...Object.keys(B.KEYS)]);
    f.text('sound', 'click', { ph: 'latch (203)', title: 'the sound when pressed: words, a name or an ID' });
    f.text('opens', 'opens / moves', { list: 'dlIds', array: true, title: 'a short link; or use the Links tab' });
    fillIds();
    return f.root;
  }
  function fillIds() { const dl = $('dlIds'); if (dl) dl.innerHTML = [...ids()].sort().map((i) => `<option value="${esc(i)}">`).join(''); }

  // ---- links ---------------------------------------------------------------------------------------------
  function renderLinks() {
    const el = $('pLinks');
    const links = st.script.links || [];
    el.innerHTML = `<p class="note">When something happens, do something to something. Or use the Link tool (L): click a switch, then a door.</p><div id="lList"></div><div class="btns"><button id="lAdd" class="primary">+ Link</button></div>
      <p class="note">when: <code>s1</code> · <code>enter hall</code> · <code>boss dies</code> · <code>all of z1 z2 die</code> · <code>pick up key1</code> · <code>d1 opens</code> · <code>level start</code> · <code>every 5 seconds</code><br>do: open, close, toggle, on, off, lock, unlock, spawn, wake, explode, exit, secret</p>`;
    const box = $('lList');
    links.forEach((l, i) => {
      const d = document.createElement('div'); d.className = 'link';
      d.innerHTML = `<input value="${esc(l.when || '')}" placeholder="when" list="dlIds"><input value="${esc(l.do || '')}" placeholder="do" list="dlDo"><input value="${esc([].concat(l.target || []).join(', '))}" placeholder="target" list="dlIds"><button title="Remove">✕</button>`;
      const [w, a, t] = d.querySelectorAll('input');
      const upd = () => edit((s) => { const L = s.links[i]; L.when = w.value.trim(); L.do = a.value.trim() || undefined; const tg = t.value.split(/\s*,\s*/).filter(Boolean); L.target = tg.length > 1 ? tg : tg[0]; if (!L.target) delete L.target; if (!L.do) delete L.do; });
      w.onchange = a.onchange = t.onchange = upd;
      d.querySelector('button').onclick = () => edit((s) => s.links.splice(i, 1));
      box.appendChild(d);
    });
    if (!document.getElementById('dlDo')) { const dl = document.createElement('datalist'); dl.id = 'dlDo'; dl.innerHTML = ['open', 'close', 'toggle', 'on', 'off', 'lock', 'unlock', 'spawn', 'wake', 'explode', 'fire', 'exit', 'secret exit', 'secret'].map((x) => `<option value="${x}">`).join(''); document.body.appendChild(dl); }
    $('lAdd').onclick = () => edit((s) => arrOf(s, 'links').push({ when: '', do: 'open', target: '' }));
    fillIds();
  }

  // ---- files ---------------------------------------------------------------------------------------------
  function download(name, data, type) {
    const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([data], { type: type || 'application/octet-stream' })); a.download = name;
    document.body.appendChild(a); a.click(); setTimeout(() => { URL.revokeObjectURL(a.href); a.remove(); }, 1000);
  }
  const mapName = () => (String(st.script.name || 'MYMAP').replace(/[^\w-]+/g, '_').toUpperCase().slice(0, 8) || 'MYMAP');
  function saveScript() { download(String(st.script.name || 'mymap').replace(/[^\w-]+/g, '_') + '.json', pretty(st.script) + '\n', 'application/json'); }
  function exportMap() {
    if (!st.res || !st.res.map) { toast('Fix the errors first (see Problems)'); return; }
    const w = st.problems.filter((p) => p.level === 'warning').length;
    if (w && !confirm(`The map has ${w} warning${w > 1 ? 's' : ''}. Download it anyway?`)) return;
    download(mapName() + '.MAP', MF.writeMap(st.res.map));
    toast(`${mapName()}.MAP: put it in your NotBlood folder and pick it under User Map`);
  }
  $('bSave').onclick = saveScript;
  $('bExport').onclick = exportMap;
  $('bOpen').onclick = () => $('fOpen').click();
  $('fOpen').onchange = async (e) => {
    const f = e.target.files[0]; e.target.value = '';
    if (!f) return;
    if (/\.map$/i.test(f.name)) { openRaw(MF.parseMap(new Uint8Array(await f.arrayBuffer())), f.name.replace(/\.map$/i, '')); return; }
    try { const s = JSON.parse(await f.text()); st.undo.push(JSON.stringify(st.script)); load(s); save(); toast('Opened ' + f.name); }
    catch (err) { toast('Not a map script: ' + err.message); }
  };
  $('bNew').onclick = (e) => {
    const m = $('menu'); m.innerHTML = '';
    const items = [['Empty bloodbath yard', () => clone(EMPTY)], ['Empty single-player map', () => ({ name: 'mymap', mode: 'single', theme: 'castle', rooms: [{ id: 'start', rect: [0, 0, 4096, 4096], things: [{ thing: 'player start' }] }] })]];
    for (const [n, s] of Object.entries(window.MSExamples || {})) items.push(['Example: ' + n, () => clone(s)]);
    for (const [t, f] of items) { const b = document.createElement('button'); b.textContent = t; b.onclick = () => { hideMenu(); st.undo.push(JSON.stringify(st.script)); load(f()); save(); }; m.appendChild(b); }
    const r = e.target.getBoundingClientRect(); m.style.left = r.left + 'px'; m.style.top = r.bottom + 4 + 'px'; m.classList.add('open');
  };
  $('bUndo').onclick = undo; $('bRedo').onclick = redo;
  $('bFit').onclick = fit;
  $('bLinks').onclick = () => { st.showLinks = !st.showLinks; $('bLinks').classList.toggle('on', st.showLinks); draw(); };
  $('status').onclick = () => showTab('right', 'pProblems');
  $('bHelp').onclick = () => $('help').showModal();
  $('cMonsters').onchange = () => { st.monsters = $('cMonsters').checked; };

  // ---- game files -----------------------------------------------------------------------------------------
  // Game files: the owner's copy on this server (/playnow/blood.zip, after its password), or pick them
  $('bGame').onclick = async () => {
    if (/^https?:/.test(location.protocol) && !(GF && GF.ready())) {
      let ok = false;
      try { ok = (await fetch('/playnow/blood.zip', { method: 'HEAD', credentials: 'same-origin' })).ok; } catch (e) { ok = false; }
      if (ok && confirm('Load the Blood files from this server (the owner\'s copy)? They stay in this browser.')) {
        try {
          await GF.loadFromUrl('/playnow/blood.zip', (f) => toast(`Downloading the Blood files… ${Math.round(f * 100)}%`));
          toast(`Game files: ${GF.tileCount()} tiles${GF.hasSounds() ? ', sounds' : ''}`);
        } catch (e) { toast('Could not load them: ' + e.message); }
        gameState(); return;
      }
    }
    toast('Pick TILES000.ART–TILES017.ART, BLOOD.RFF and SOUNDS.RFF from your Blood folder (or play the game at /play/ once: Map Studio then uses its files)');
    $('fGame').click();
  };
  $('fGame').onchange = async (e) => {
    const files = [...e.target.files]; e.target.value = '';
    if (!files.length) return;
    try { await GF.load(files); toast(`Game files: ${GF.tileCount()} tiles${GF.palette() ? ', palette and animations' : ' (also pick BLOOD.RFF for the colours)'}${GF.hasSounds && GF.hasSounds() ? ', sounds' : ' (pick SOUNDS.RFF too for sounds)'}`); }
    catch (err) { toast('Could not read them: ' + err.message); }
    gameState();
  };
  function gameState() { $('bGame').classList.toggle('on', !!(GF && GF.ready())); if (GF && GF.ready()) $('bGame').classList.remove('primary'); $('bGame').textContent = GF && GF.ready() ? 'Game files ✓' : 'Game files'; const t = $('pTex'); if (t.classList.contains('on')) renderTextures(); }

  // ---- 3D and walking -------------------------------------------------------------------------------------
  function playableMap() {
    if (!st.res || !(st.res.map || st.res.partial)) { toast('Nothing to show yet'); return null; }
    return MF.parseMap(MF.writeMap(st.res.map || st.res.partial));
  }
  // editing from inside the walk: the room Caleb stands in, its floor, ceiling or walls
  function edit3d(q, api) {
    const sec = st.imap && st.imap.sectors[q.sector];
    const own = sec && sec.owner;
    if (!own) return 'Nothing here';
    const room = own.stepOf || own;
    const at = topPath(room.conn ? room.conn.at : room.at);
    if (!at) return 'Nothing to change here';
    if (at.startsWith('use[')) return `This is part of the template "${getAt(at.split('.')[0]).id || autoUseId(at.split('.')[0])}": change its options in the editor`;
    if (room.conn) return `This is ${room.conn.type} "${room.conn.id}": change it in the editor`;
    const o = getAt(at);
    if (!o) return 'Nothing to change here';
    const texKey = q.surface === 'wall' ? 'wall' : q.surface;
    const tileNow = q.surface === 'floor' ? st.imap.sectors[q.sector].floorpicnum : q.surface === 'ceiling' ? st.imap.sectors[q.sector].ceilingpicnum : room.tex.wall;
    const name = room.id && room.id[0] !== '#' ? room.id : at;
    if (q.action === 'tell') {
      const tn = T.nameOf ? T.nameOf(tileNow) : null;
      return `${name}: ${q.surface} ${tn || ''} (tile ${tileNow}) · floor ${room.floor} · ceiling ${room.sky ? 'sky' : room.ceil}`;
    }
    let msg = '';
    const step = q.fine ? 16 : 128;
    edit(() => {
      const r = getAt(at);
      if (q.action === 'up' || q.action === 'down') {
        const d = q.action === 'up' ? step : -step;
        if (q.surface === 'ceiling') {
          if (room.sky) { msg = 'It is open sky'; return; }
          if (r.height !== undefined) r.height += d; else if (r.ceiling !== undefined) r.ceiling += d; else r.height = room.ceil - room.floor + d;
          msg = `${name}: ceiling ${room.ceil + d}`;
        } else {
          if (r.floor !== undefined) r.floor += d; else if (r.raise !== undefined) r.raise += d; else if (r.sink !== undefined) r.sink -= d; else if (room.parent) r.raise = d; else r.floor = room.floor + d;
          if (q.surface === 'wall') msg = `${name}: floor ${room.floor + d} (look up or down for floor and ceiling)`; else msg = `${name}: floor ${room.floor + d}`;
        }
      } else {
        // the next texture of the same kind
        const cur = T.LIST.findIndex((e) => e[1] === tileNow);
        const cat = cur >= 0 ? T.LIST[cur][2] : null;
        const list = T.LIST.filter((e) => !cat || e[2] === cat).filter((e) => !(T.SEETHROUGH && T.SEETHROUGH.has(e[1])));
        let i = list.findIndex((e) => e[1] === tileNow);
        i = (i + (q.action === 'nexttex' ? 1 : -1) + list.length) % list.length;
        const t = Object.assign({}, r.tex || {}); t[texKey] = list[i][0]; r.tex = t;
        delete r[texKey + '_tex'];
        msg = `${name}: ${q.surface} ${list[i][0]} (${list[i][3]})`;
      }
    }, true);
    if (!msg) return 'No change';
    // build it again and carry on from the same place
    if (st.res && (st.res.map || st.res.partial)) { api.close(); openWalk({ state: q.at, after: msg }); }
    return msg;
  }
  function openWalk(o) {
    const map = playableMap(); if (!map) return;
    let at;
    if (o && o.state) at = o.state;
    if (o && o.at) {
      const s = GEO.sectorAt(map, o.at[0], o.at[1], -1);
      if (s < 0) { toast('That is inside a wall'); return; }
      at = { x: o.at[0], y: o.at[1], z: -GEO.slopeZ(map, s, o.at[0], o.at[1], false) / 16, ang: -Math.PI / 2, sector: s };
    }
    const api = window.Play.open(map, $('overlay'), { walk: true, at, monsters: st.monsters, onEdit: edit3d, onMonsters: (on) => { st.monsters = on; $('cMonsters').checked = on; } });
    if (o && o.state) { api.walker.st.pitch = o.state.pitch || 0; if (o.after) api.message(o.after); }
  }
  function open3d() { const map = playableMap(); if (map) window.Play.open(map, $('overlay'), { walk: false, monsters: st.monsters }); }
  $('b3d').onclick = () => open3d();
  $('bWalk').onclick = () => openWalk();

  // ---- playing it in the real game -------------------------------------------------------------------------
  // On a NotBlood server, /play/ is the game in the browser: the map goes to it through localStorage (same
  // site) and play/?testmap=1 starts it. Anywhere else: download it and start it in the game.
  let webGame = null;
  async function hasWebGame() {
    if (webGame !== null) return webGame;
    if (!/^https?:/.test(location.protocol)) return (webGame = false);
    try { const r = await fetch('/play/', { method: 'HEAD', cache: 'no-store' }); webGame = r.ok; } catch (e) { webGame = false; }
    return webGame;
  }
  function b64(bytes) { let s = ''; for (let i = 0; i < bytes.length; i += 0x8000) s += String.fromCharCode.apply(null, bytes.subarray(i, i + 0x8000)); return btoa(s); }
  $('bGameplay').onclick = async () => {
    if (!st.res || !st.res.map) { toast('Fix the errors first (see Problems)'); return; }
    const web = await hasWebGame();
    $('pMonsters').checked = st.monsters;
    $('pBrowser').disabled = !web;
    $('pWeb').textContent = web ? 'This server has NotBlood for the browser: the map opens there (your Blood files must be in it once).' : 'Playing in the browser works when Map Studio is opened from a NotBlood server (http://<server>/mapstudio).';
    $('pCmd').textContent = `notblood -map ${mapName()}.MAP -skill ${$('pSkill').value}${$('pMonsters').checked ? '' : ' -nodudes 0'}`;
    $('pSkill').onchange = $('pMonsters').onchange = () => { $('pCmd').textContent = `notblood -map ${mapName()}.MAP -skill ${$('pSkill').value}${$('pMonsters').checked ? '' : ' -nodudes 0'}`; };
    $('playDlg').showModal();
  };
  $('pDownload').onclick = () => { download(mapName() + '.MAP', MF.writeMap(st.res.map)); };
  $('pBrowser').onclick = () => {
    const t = { name: mapName() + '.MAP', data: b64(MF.writeMap(st.res.map)), skill: +$('pSkill').value, monsters: $('pMonsters').checked };
    try { localStorage.setItem('notblood.testmap', JSON.stringify(t)); } catch (e) { toast('The map is too big to hand over here; download it instead'); return; }
    $('playDlg').close();
    window.open('/play/?testmap=1', 'notblood');
  };

  // ---- the raw editor (every field of every sector, wall and sprite: the old editor's full mode) -----------
  function openRaw(map, name) {
    if (!window.FullEditor) { toast('The raw editor did not load'); return; }
    window.FullEditor.open(map, name || mapName());
  }
  $('bRaw').onclick = () => {
    if (!st.res || !st.res.map) { toast('Fix the errors first: the raw editor works on the built map'); return; }
    if (!confirm('The raw editor changes the built .MAP directly (sectors, walls, sprites, every x-field). Those changes don\'t go back into the script. Open it?')) return;
    openRaw(MF.parseMap(MF.writeMap(st.res.map)), mapName());
  };
  window.MapMakerUI = {
    toast,
    onFullClosed() {},
    drawTile(canvas, n) { if (!canvas) return; const c = texSwatch(n, canvas.width || 40); canvas.getContext('2d').drawImage(c, 0, 0, canvas.width, canvas.height); },
    openTiles(cur, _, cb) { const n = prompt('Tile number or texture name (see the Textures tab)', cur); if (n == null) return; const t = /^\d+$/.test(n.trim()) ? +n : T.tile(n.trim()); if (t == null) toast('No texture "' + n + '"'); else cb(t); },
  };

  // ---- misc ----------------------------------------------------------------------------------------------
  function toast(t) { const el = $('toast'); el.textContent = t; el.classList.add('show'); clearTimeout(toast.t); toast.t = setTimeout(() => el.classList.remove('show'), 3200); }
  window.addEventListener('resize', resize);
  $('tools').innerHTML = TOOLS.map(([t, n, k, d]) => `<button data-t="${t}" title="${esc(d)} (${k})">${esc(n)}</button>`).join('');
  document.querySelectorAll('#tools button').forEach((b) => b.onclick = () => setTool(b.dataset.t));
  if (innerWidth <= 900) { const b = document.createElement('button'); b.textContent = '☰'; b.onclick = () => $('app').classList.toggle('showleft'); $('top').insertBefore(b, $('top').firstChild); }

  // start: the last script, or ?example=, or the estate
  renderAdd();
  let start = null;
  const q = new URLSearchParams(location.search);
  if (q.get('example') && window.MSExamples && window.MSExamples[q.get('example')]) start = clone(window.MSExamples[q.get('example')]);
  if (!start) try { start = JSON.parse(localStorage.getItem(SAVE_KEY)); } catch (e) { start = null; }
  if (!start) start = window.MSExamples && window.MSExamples.estate ? clone(window.MSExamples.estate) : clone(EMPTY);
  setTool('select');
  resize();
  load(start);
  // the real textures, animations and sounds: what this browser kept, or else the Blood folder the browser
  // game on this site (/play/) already has
  (async () => {
    if (!GF) return;
    try { await GF.restore(); } catch (e) { /* nothing kept */ }
    if (!(GF.ready() && GF.hasSounds && GF.hasSounds()) && GF.loadFromBrowserGame) {
      try { const r = await GF.loadFromBrowserGame(); if (r && GF.ready()) toast(`Real textures: using the Blood files of the game in this browser (${GF.tileCount()} tiles${GF.hasSounds() ? ', sounds' : ''})`); } catch (e) { /* no game here */ }
    }
    gameState();
    if (!GF.ready()) $('bGame').classList.add('primary');
  })();
  if (GF && GF.onChange) GF.onChange(gameState);
  // for tests and agents driving the page
  window.MapStudio = { st, load, edit, compile, select, pick, setTool, toScreen, toWorld, openWalk, open3d, fit, goTo, getAt, rename, undo, redo, useTool };
})();
