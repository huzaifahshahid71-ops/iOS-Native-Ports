// node test_gamefiles.js [TILES.ART]: reads an ART file and a made-up encrypted RFF the way
// resource.cpp writes them (Blood's own files aren't in the repository)
global.window = global;
require('./gamefiles.js');
const fs = require('fs');
const G = global.GameFiles;
let failed = 0;
const expect = (c, what) => { if (!c) { failed++; console.log('FAIL: ' + what); } };
(async () => {
  const art = process.argv[2];
  if (art) {
    const buf = fs.readFileSync(art);
    const n = G.addArt(buf.buffer.slice(buf.byteOffset, buf.byteOffset + buf.length));
    expect(n > 0, 'tiles read from ' + art);
    console.log(art + ': ' + n + ' tiles, highest ' + G.maxTile());
  }
  // an RFF (version 0x301, encrypted dictionary) with BLOOD.PAL (6-bit, encrypted data) and NORMAL.PLU
  const crypt = (b, key) => { for (let i = 0; i < b.length; i++, key = (key + 1) & 0xffff) b[i] ^= (key >> 1) & 0xff; };
  const pal = new Uint8Array(768).map((_, i) => i % 64), plu = new Uint8Array(64 * 256).map((_, i) => (i * 7) & 255);
  const files = [['PAL', 'BLOOD', pal, 16], ['PLU', 'NORMAL', plu, 0], ['RAW', 'OTHER', new Uint8Array(10), 0]];
  let off = 32; const parts = [];
  const dict = new Uint8Array(files.length * 48); const dv = new DataView(dict.buffer);
  files.forEach(([type, name, data, flags], i) => {
    const d = data.slice(); if (flags & 16) crypt(d.subarray(0, Math.min(256, d.length)), 0);
    parts.push(d); dv.setUint32(i * 48 + 16, off, true); dv.setUint32(i * 48 + 20, d.length, true); dict[i * 48 + 32] = flags;
    for (let k = 0; k < 3; k++) dict[i * 48 + 33 + k] = type.charCodeAt(k);
    for (let k = 0; k < name.length; k++) dict[i * 48 + 36 + k] = name.charCodeAt(k);
    off += d.length;
  });
  const version = 0x301; crypt(dict, (off + (version & 0xff) * off) & 0xffff);
  const head = new Uint8Array(32); const hv = new DataView(head.buffer);
  hv.setUint32(0, 0x1a464652, true); hv.setUint16(4, version, true); hv.setUint32(8, off, true); hv.setUint32(12, files.length, true);
  const file = new File([head, ...parts, dict], 'BLOOD.RFF');
  const r = await G.readRff(file);
  expect(r.pal[3] === 12 && r.pal[63] === 255, 'palette read and made 8-bit');
  expect(r.pal.length === 768 && r.pal[5] === ((5 % 64) << 2 | (5 % 64) >> 4), 'palette values');
  expect(r.plu && r.plu[100] === plu[100] && r.plu[16383] === plu[16383], 'shade table read');
  // animations: a SEQ and a QAV made by hand, laid out as seq.h and qav.h say
  {
    const sq = new Uint8Array(16 + 2 * 8), dv = new DataView(sq.buffer);
    sq.set([0x53, 0x45, 0x51, 0x1a]); dv.setInt16(4, 0x301, true); dv.setInt16(6, 2, true); dv.setInt16(8, 14, true);
    // frame 0: tile 1170, xrepeat 38, yrepeat 40, shade -8, pal 3, x-flipped; frame 1: tile 4096 + 5 (tile2 = 1)
    dv.setUint32(16, 1170 | (38 << 16) | (40 << 24), true); dv.setUint32(20, (0xf8) | (3 << 8) | (1 << 19), true);
    dv.setUint32(24, 5 | (38 << 16) | (38 << 24), true); dv.setUint32(28, 1 << 21, true);
    G.addAnim('SEQ', 4360, sq);
    const q = G.seq(4360);
    expect(q && q.frames.length === 2 && q.ticksPerFrame === 14, 'SEQ header');
    expect(q.frames[0].tile === 1170 && q.frames[0].xrepeat === 38 && q.frames[0].yrepeat === 40 && q.frames[0].shade === -8 && q.frames[0].pal === 3 && q.frames[0].xflip, 'SEQ frame fields');
    expect(q.frames[1].tile === 4096 + 5 && !q.frames[1].xflip, 'SEQ tiles past 4095');
    const qa = new Uint8Array(0x24 + 204), qv = new DataView(qa.buffer);
    qv.setInt32(8, 1, true); qv.setInt32(0xc, 5, true); qv.setInt32(0x10, 5, true); qv.setInt32(0x14, 160, true); qv.setInt32(0x18, 199, true);
    const t0 = 0x24 + 12; qv.setInt32(t0, 2629, true); qv.setInt32(t0 + 4, 28, true); qv.setInt32(t0 + 8, -15, true); qv.setInt32(t0 + 12, 65536, true); qv.setInt8(t0 + 20, -4);
    G.addAnim('QAV', 52, qa);
    const w = G.qav(52);
    expect(w && w.frames.length === 1 && w.duration === 5 && w.x === 160 && w.y === 199, 'QAV header');
    expect(w.frames[0].tiles.length === 1 && w.frames[0].tiles[0].picnum === 2629 && w.frames[0].tiles[0].y === -15 && w.frames[0].tiles[0].shade === -4, 'QAV tiles');
    expect(G.seqIds().includes(4360) && G.qavIds().includes(52), 'listed');
  }
  // SOUNDS.RFF: a short sound definition (the sample name not padded) and its samples, in an unencrypted RFF
  {
    const sfx = new Uint8Array(20 + 5), sv = new DataView(sfx.buffer);
    sv.setInt32(0, 80, true); sv.setInt32(12, 5, true); sv.setInt32(16, 2, true); sfx.set([0x52, 0x41, 0x49, 0x4e, 0], 20); // "RAIN", format 5 (22050 Hz), loop at 2
    const raw = new Uint8Array([128, 255, 0, 128, 64]);
    const dictAt = 32 + sfx.length + raw.length, dict2 = new Uint8Array(2 * 48), dv2 = new DataView(dict2.buffer);
    const entry = (k, at, size, type, name, id) => { const e = k * 48; dv2.setUint32(e + 16, at, true); dv2.setUint32(e + 20, size, true); for (let i = 0; i < 3; i++) dict2[e + 33 + i] = type.charCodeAt(i); for (let i = 0; i < name.length; i++) dict2[e + 36 + i] = name.charCodeAt(i); dv2.setInt32(e + 44, id, true); };
    entry(0, 32, sfx.length, 'SFX', 'RAIN2', 27); entry(1, 32 + sfx.length, raw.length, 'RAW', 'RAIN', 0);
    const head2 = new Uint8Array(32), hv = new DataView(head2.buffer);
    hv.setUint32(0, 0x1a464652, true); hv.setUint16(4, 0x200, true); hv.setUint32(8, dictAt, true); hv.setUint32(12, 2, true);
    const r = await G.readSounds(new File([head2, sfx, raw, dict2], 'SOUNDS.RFF'));
    G.addSounds(r);
    const snd = G.sound(27);
    expect(snd && snd.name === 'RAIN' && snd.rate === 22050 && snd.loopStart === 2 && snd.relVol === 80, 'sound definition read');
    expect(snd && snd.samples.length === 5 && snd.samples[1] === 255, 'its samples');
    expect(G.hasSounds() && G.sound(28) === null, 'only the sounds that are there');
  }
  console.log(failed ? failed + ' file checks failed' : 'game file checks passed');
  process.exit(failed ? 1 : 0);
})();
