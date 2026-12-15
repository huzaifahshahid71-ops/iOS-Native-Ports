// Writes lib/tileinfo.js: the size, offsets and animation numbers of every Blood tile, read from your
// own TILES000-017.ART. Only numbers go in the file, no pictures.
//   node tools/mktileinfo.js <folder with TILES*.ART>
'use strict';
const fs = require('fs');
const path = require('path');

const dir = process.argv[2];
if (!dir) { console.error('usage: node tools/mktileinfo.js <folder with TILES000.ART ...>'); process.exit(2); }
const tiles = [];
for (const f of fs.readdirSync(dir).filter((n) => /^tiles\d{3}\.art$/i.test(n)).sort()) {
  const b = fs.readFileSync(path.join(dir, f));
  const d = new DataView(b.buffer, b.byteOffset, b.byteLength);
  const start = d.getInt32(8, true), end = d.getInt32(12, true), n = end - start + 1;
  if (n <= 0 || n > 4096) throw new Error(f + ': bad tile range');
  for (let i = 0; i < n; i++) {
    const w = d.getInt16(16 + i * 2, true), h = d.getInt16(16 + n * 2 + i * 2, true);
    const pa = d.getUint32(16 + n * 4 + i * 4, true);
    if (w <= 0 || h <= 0) continue;
    const frames = pa & 63, type = (pa >> 6) & 3, xo = (pa >> 8) << 24 >> 24, yo = (pa >> 16) << 24 >> 24, speed = (pa >> 24) & 15, view = (pa >> 28) & 15;
    tiles[start + i] = [w, h, xo, yo, frames | (type << 6) | (speed << 8) | (view << 12)];
  }
}
const out = path.join(__dirname, '..', 'lib', 'tileinfo.js');
const body = tiles.map((t) => (t ? t.join(',') : '')).join(';');
fs.writeFileSync(out, `// Blood tile sizes, made by tools/mktileinfo.js from the game's ART files: numbers only, no pictures.
// Each entry: width, height, x offset, y offset, animation (frames | type<<6 | speed<<8 | view<<12).
(function (root) {
  const raw = ${JSON.stringify(body)};
  const list = raw.split(';').map((s) => (s ? s.split(',').map(Number) : null));
  const info = (n) => {
    const t = list[n];
    if (!t) return null;
    return { w: t[0], h: t[1], xofs: t[2], yofs: t[3], frames: t[4] & 63, animType: (t[4] >> 6) & 3, speed: (t[4] >> 8) & 15, view: (t[4] >> 12) & 15 };
  };
  const api = { info, count: list.length };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.MSTileInfo = api;
})(typeof window !== 'undefined' ? window : this);
`);
console.log('wrote', out, tiles.filter(Boolean).length, 'tiles,', fs.statSync(out).size, 'bytes');
