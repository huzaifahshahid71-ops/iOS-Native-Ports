// Map Studio: a picture of a map seen from above, as SVG. Floors are shaded by height (darker is lower),
// walls are black, open edges grey, the sky is blue-tinted; things are marked and labelled; links are drawn
// as arrows from what triggers to what moves. Good for checking a map without the game, and for agents
// that read pictures.
//
//   MSTopView.svg(map, {labels: summary.rooms, links: true, width: 1600})
(function (root) {
  'use strict';
  const NODE = typeof module !== 'undefined' && module.exports;
  const V = NODE ? require('./validate.js') : root.MSValidate;

  const esc = (s) => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;');
  // what a sprite is, for its mark: [colour, letter]
  function markOf(s) {
    const t = s.type;
    if (t === 1) return ['#0a0', 'S', 'start'];
    if (t === 2) return ['#0c6', 'B', 'bloodbath start'];
    if (t >= 40 && t <= 50) return ['#e80', 'W', 'weapon'];
    if (t >= 60 && t <= 81) return ['#c90', 'a', 'ammo'];
    if (t >= 100 && t <= 106) return ['#f0f', 'K', 'key'];
    if (t >= 107 && t <= 111) return ['#e22', '+', 'health'];
    if (t >= 112 && t <= 145) return ['#a6f', 'P', 'power-up'];
    if (t >= 200 && t < 260) return ['#d00', 'M', 'monster'];
    if (t >= 20 && t <= 23) return ['#08f', 'X', 'switch'];
    if (t === 18) return ['#d00', 'm', 'spawner'];
    if (t === 8) return ['#0cc', 'T', 'teleport target'];
    if (t >= 400 && t < 460) return ['#f60', '!', 'hazard'];
    return null;
  }

  function svg(map, opts) {
    opts = opts || {};
    const S = map.sectors, W = map.walls, SP = map.sprites;
    let x0 = Infinity, y0 = Infinity, x1 = -Infinity, y1 = -Infinity;
    for (const w of W) { x0 = Math.min(x0, w.x); y0 = Math.min(y0, w.y); x1 = Math.max(x1, w.x); y1 = Math.max(y1, w.y); }
    if (!isFinite(x0)) return '<svg xmlns="http://www.w3.org/2000/svg"/>';
    const pad = 512;
    x0 -= pad; y0 -= pad; x1 += pad; y1 += pad;
    const width = opts.width || 1600, sc = width / (x1 - x0), height = Math.round((y1 - y0) * sc);
    const X = (x) => ((x - x0) * sc).toFixed(1), Y = (y) => ((y - y0) * sc).toFixed(1);
    let zmin = Infinity, zmax = -Infinity;
    for (const s of S) { zmin = Math.min(zmin, -s.floorz); zmax = Math.max(zmax, -s.floorz); }
    const out = [];
    out.push(`<svg xmlns="http://www.w3.org/2000/svg" width="${width}" height="${height}" viewBox="0 0 ${width} ${height}" font-family="sans-serif">`);
    out.push(`<rect width="100%" height="100%" fill="#222"/>`);
    // grid every 1024 units
    const g = [];
    for (let x = Math.ceil(x0 / 1024) * 1024; x < x1; x += 1024) g.push(`M${X(x)} 0V${height}`);
    for (let y = Math.ceil(y0 / 1024) * 1024; y < y1; y += 1024) g.push(`M0 ${Y(y)}H${width}`);
    out.push(`<path d="${g.join('')}" stroke="#2c2c2c" stroke-width="1"/>`);
    // floors
    S.forEach((s, si) => {
      const loops = V.loopsOf(map, si);
      if (!loops) return;
      const d = loops.map((l) => 'M' + l.map((i) => `${X(W[i].x)} ${Y(W[i].y)}`).join('L') + 'Z').join('');
      const h = zmax > zmin ? (-s.floorz - zmin) / (zmax - zmin) : 0.5;
      const v = Math.round(70 + 150 * h);
      let fill = s.ceilingstat & 1 ? `rgb(${v - 20},${v},${Math.min(255, v + 30)})` : `rgb(${v},${v},${v - 10})`;
      const x = s.ext || {};
      if (x.damageType) fill = '#a33';
      else if (s.type === 600 && x.onCeilZ !== x.offCeilZ && x.onFloorZ === x.offFloorZ) fill = '#a76';
      else if (s.type === 600) fill = '#69c';
      else if (s.type === 604) fill = '#3cc';
      if (x.txID === 2 && x.command === 64) fill = '#c9c';
      if (x.txID === 4 || x.txID === 5) fill = '#6c6';
      out.push(`<path d="${d}" fill="${fill}" fill-rule="evenodd"><title>sector ${si}: floor ${-s.floorz / 16}, ceiling ${s.ceilingstat & 1 ? 'sky' : -s.ceilingz / 16}${s.type ? ', type ' + s.type : ''}</title></path>`);
    });
    // walls: solid black, open edges with a height change grey
    const solid = [], step = [];
    W.forEach((w, i) => {
      const w2 = W[w.point2];
      const seg = `M${X(w.x)} ${Y(w.y)}L${X(w2.x)} ${Y(w2.y)}`;
      if (w.nextsector < 0) solid.push(seg);
      else if (i < w.nextwall) {
        const a = S[W[w.nextwall].nextsector], b = S[w.nextsector];
        if (a && b && (a.floorz !== b.floorz || a.type === 600 || b.type === 600)) step.push(seg);
      }
      if (w.cstat & 16 && w.overpicnum) step.push(seg);
    });
    out.push(`<path d="${step.join('')}" stroke="#555" stroke-width="1.5" fill="none"/>`);
    out.push(`<path d="${solid.join('')}" stroke="#000" stroke-width="2.5" fill="none" stroke-linecap="round"/>`);
    // links: arrows from what sends to what listens
    if (opts.links !== false) {
      const where = new Map();
      const centre = (si) => { const s = S[si]; let cx = 0, cy = 0; for (let k = s.wallptr; k < s.wallptr + s.wallnum; k++) { cx += W[k].x; cy += W[k].y; } return [cx / s.wallnum, cy / s.wallnum]; };
      const add = (ch, p) => { if (!where.has(ch)) where.set(ch, { tx: [], rx: [] }); return where.get(ch); };
      S.forEach((s, si) => { if (s.ext && s.ext.rxID >= 100) add(s.ext.rxID).rx.push(centre(si)); if (s.ext && s.ext.txID >= 100) add(s.ext.txID).tx.push(centre(si)); });
      SP.forEach((s) => { if (s.ext && s.ext.rxID >= 100) add(s.ext.rxID).rx.push([s.x, s.y]); if (s.ext && s.ext.txID >= 100) add(s.ext.txID).tx.push([s.x, s.y]); });
      out.push('<defs><marker id="ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path d="M0 0L10 5L0 10z" fill="#fd0"/></marker></defs>');
      for (const [, v] of where) for (const a of v.tx) for (const b of v.rx) {
        if (Math.hypot(a[0] - b[0], a[1] - b[1]) < 64) continue;
        out.push(`<path d="M${X(a[0])} ${Y(a[1])}L${X(b[0])} ${Y(b[1])}" stroke="#fd0" stroke-width="1.2" stroke-dasharray="5 3" fill="none" marker-end="url(#ah)" opacity="0.8"/>`);
      }
    }
    // things
    const r = Math.max(3, Math.min(9, 160 * sc));
    SP.forEach((s, i) => {
      const m = markOf(s);
      if (!m) {
        if (s.cstat & 32768 || s.statnum === 10) return;
        out.push(`<circle cx="${X(s.x)}" cy="${Y(s.y)}" r="${(r * 0.45).toFixed(1)}" fill="#999"><title>sprite ${i}: type ${s.type}, picture ${s.picnum}</title></circle>`);
        return;
      }
      const a = (s.ang / 2048) * Math.PI * 2;
      out.push(`<g><title>sprite ${i}: ${m[2]} (type ${s.type})</title><circle cx="${X(s.x)}" cy="${Y(s.y)}" r="${r.toFixed(1)}" fill="${m[0]}" stroke="#000"/>` +
        (m[1] === 'S' || m[1] === 'B' || m[1] === 'M' ? `<path d="M${X(s.x)} ${Y(s.y)}l${(Math.cos(a) * r * 1.8).toFixed(1)} ${(Math.sin(a) * r * 1.8).toFixed(1)}" stroke="#000" stroke-width="1.5"/>` : '') +
        `<text x="${X(s.x)}" y="${(+Y(s.y) + r * 0.38).toFixed(1)}" font-size="${(r * 1.1).toFixed(1)}" text-anchor="middle" fill="#fff" font-weight="bold">${m[1]}</text></g>`);
    });
    // room names
    if (opts.labels) for (const [id, info] of Object.entries(opts.labels)) {
      if (!info.box || id.includes('~')) continue;
      const b = info.box, w = (b[2] - b[0]) * sc;
      if (w < 40 && !opts.allLabels) continue;
      const fs = Math.max(9, Math.min(16, w / Math.max(4, id.length) * 1.4));
      out.push(`<text x="${X((b[0] + b[2]) / 2)}" y="${Y(b[1])}" dy="${(fs + 2).toFixed(0)}" font-size="${fs.toFixed(0)}" text-anchor="middle" fill="#fff" stroke="#000" stroke-width="3" paint-order="stroke">${esc(id)}</text>`);
    }
    // scale bar: 1024 units, and Caleb's size
    out.push(`<g transform="translate(12 ${height - 16})"><path d="M0 0H${(1024 * sc).toFixed(1)}" stroke="#fff" stroke-width="3"/><text y="-6" font-size="11" fill="#fff">1024 units (Caleb is ${384}x${1082})</text></g>`);
    out.push('</svg>');
    return out.join('\n');
  }

  const api = { svg, markOf };
  if (NODE) module.exports = api;
  else root.MSTopView = api;
})(typeof window !== 'undefined' ? window : this);
