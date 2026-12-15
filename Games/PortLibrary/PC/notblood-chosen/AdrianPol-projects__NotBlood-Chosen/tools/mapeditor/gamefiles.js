// Blood Map Maker: the player's own Blood files, for real textures in the 3D view and the tile
// picker. Nothing of Blood is included: the player picks TILES000.ART ... TILES017.ART (and any
// TILES0xx.ART of mods) and BLOOD.RFF from their game folder once; they're kept in this browser.
//
// ART: Build's tile files (header, sizes, animation info, then each tile's pixels column by column).
// RFF: Blood's archive; the palette (BLOOD.PAL) and the shading table (NORMAL.PLU) come from it.
// Both read the way the game reads them (source/build tiles, source/blood/src/resource.cpp).
(function (root) {
  'use strict';

  const DB = 'bloodmapmaker', STORE = 'files';
  const tiles = new Map(); // tile number -> { w, h, data (Uint8Array, column by column), picanm }
  let palette = null;      // Uint8Array(768), 0..255
  let shades = null;       // Uint8Array(64 * 256): shade -> palette index -> palette index
  let listeners = [];
  const seqs = new Map(), qavs = new Map(); // id -> raw bytes of Blood's animation files (from BLOOD.RFF)
  const sfxs = new Map(), raws = new Map(); // SOUNDS.RFF: sound id -> { format, loopStart, relVol, raw }, sample name -> 8-bit samples

  function u16(dv, o) { return dv.getUint16(o, true); }

  // one ART file into the tile table
  function addArt(buf) {
    // newer tools put "BUILDART" in front of the usual header (tiles.cpp reads both)
    const sig = new Uint8Array(buf, 0, Math.min(8, buf.byteLength));
    if (String.fromCharCode(...sig) === 'BUILDART') buf = buf.slice(8);
    const dv = new DataView(buf);
    if (buf.byteLength < 16 || dv.getInt32(0, true) !== 1) throw new Error('not a Build ART file');
    const first = dv.getInt32(8, true), last = dv.getInt32(12, true), n = last - first + 1;
    if (first < 0 || n <= 0 || n > 30720 || 16 + n * 8 > buf.byteLength) throw new Error('damaged ART file');
    let pos = 16 + n * 8;
    let count = 0;
    for (let i = 0; i < n; i++) {
      const w = dv.getInt16(16 + i * 2, true), h = dv.getInt16(16 + n * 2 + i * 2, true);
      const picanm = dv.getInt32(16 + n * 4 + i * 4, true);
      if (w <= 0 || h <= 0) continue;
      if (pos + w * h > buf.byteLength) throw new Error('damaged ART file');
      tiles.set(first + i, { w, h, data: new Uint8Array(buf, pos, w * h), picanm });
      pos += w * h;
      count++;
    }
    return count;
  }

  function rffCrypt(bytes, key) { // Resource::Crypt: xor with (key >> 1), key counting up
    for (let i = 0; i < bytes.length; i++, key = (key + 1) & 0xffff) bytes[i] ^= (key >> 1) & 0xff;
  }

  // BLOOD.PAL and NORMAL.PLU out of BLOOD.RFF, reading only the parts needed (it's big)
  async function readRff(file) {
    const head = new DataView(await file.slice(0, 32).arrayBuffer());
    if (head.byteLength < 32 || head.getUint32(0, true) !== 0x1a464652) throw new Error('not an RFF file'); // "RFF\x1a"
    const version = u16(head, 4), offset = head.getUint32(8, true), count = head.getUint32(12, true);
    if (count > 100000 || offset + count * 48 > file.size) throw new Error('damaged RFF file');
    const dict = new Uint8Array(await file.slice(offset, offset + count * 48).arrayBuffer());
    if ((version & 0xff00) === 0x300) rffCrypt(dict, (offset + (version & 0xff) * offset) & 0xffff);
    else if ((version & 0xff00) !== 0x200) throw new Error('unknown RFF version');
    const dv = new DataView(dict.buffer);
    const str = (o, n) => { let s = ''; for (let i = 0; i < n && dict[o + i]; i++) s += String.fromCharCode(dict[o + i]); return s.toUpperCase(); };
    const found = {}, anims = { SEQ: new Map(), QAV: new Map() };
    for (let i = 0; i < count; i++) {
      const e = i * 48, type = str(e + 33, 3), name = str(e + 36, 8), flags = dict[e + 32], id = dv.getInt32(e + 44, true);
      // animations: monsters' and things' sequences (SEQ) and the weapons in Caleb's hands (QAV)
      if ((type === 'SEQ' || type === 'QAV') && id >= 0) {
        const at = dv.getUint32(e + 16, true), size = dv.getUint32(e + 20, true);
        if (size > 0 && size < 1 << 20 && at + size <= file.size && !anims[type].has(id)) {
          const data = new Uint8Array(await file.slice(at, at + size).arrayBuffer());
          if (flags & 16) rffCrypt(data.subarray(0, Math.min(256, data.length)), 0);
          anims[type].set(id, data);
        }
        continue;
      }
      const key = type === 'PAL' && (name === 'BLOOD' || ((flags & 1) && id === 0)) ? 'pal' : type === 'PLU' && name === 'NORMAL' ? 'plu' : null;
      if (!key || found[key]) continue;
      const at = dv.getUint32(e + 16, true), size = dv.getUint32(e + 20, true);
      if (at + size > file.size) continue;
      const data = new Uint8Array(await file.slice(at, at + size).arrayBuffer());
      if (flags & 16) rffCrypt(data.subarray(0, Math.min(256, data.length)), 0);
      found[key] = data;
    }
    if (!found.pal || found.pal.length < 768) throw new Error('BLOOD.PAL not found in this RFF');
    let pal = found.pal.slice(0, 768);
    if (pal.every((v) => v < 64)) pal = pal.map((v) => (v << 2) | (v >> 4)); // 6-bit palettes
    return { pal, plu: found.plu && found.plu.length >= 64 * 256 ? found.plu.slice(0, 64 * 256) : null, seq: anims.SEQ, qav: anims.QAV };
  }

  // SOUNDS.RFF: every sound definition (SFX, sound.h: relVol, pitch, pitchRange, format, loopStart, rawName) and
  // the 8-bit unsigned samples (RAW) they name
  async function readSounds(file) {
    const head = new DataView(await file.slice(0, 32).arrayBuffer());
    if (head.byteLength < 32 || head.getUint32(0, true) !== 0x1a464652) throw new Error('not an RFF file');
    const version = u16(head, 4), offset = head.getUint32(8, true), count = head.getUint32(12, true);
    if (count > 100000 || offset + count * 48 > file.size) throw new Error('damaged RFF file');
    const dict = new Uint8Array(await file.slice(offset, offset + count * 48).arrayBuffer());
    if ((version & 0xff00) === 0x300) rffCrypt(dict, (offset + (version & 0xff) * offset) & 0xffff);
    const dv = new DataView(dict.buffer);
    const str = (o, n) => { let t = ''; for (let i = 0; i < n && dict[o + i]; i++) t += String.fromCharCode(dict[o + i]); return t.toUpperCase(); };
    const entries = { SFX: new Map(), RAW: new Map() };
    for (let i = 0; i < count; i++) {
      const e = i * 48, type = str(e + 33, 3);
      if (type !== 'SFX' && type !== 'RAW') continue;
      const at = dv.getUint32(e + 16, true), size = dv.getUint32(e + 20, true), flags = dict[e + 32];
      if (at + size > file.size) continue;
      if (type === 'SFX') entries.SFX.set(dv.getInt32(e + 44, true), { at, size, flags });
      else entries.RAW.set(str(e + 36, 8), { at, size, flags });
    }
    const read = async (en) => { const b = new Uint8Array(await file.slice(en.at, en.at + en.size).arrayBuffer()); if (en.flags & 16) rffCrypt(b.subarray(0, Math.min(256, b.length)), 0); return b; };
    const sfx = new Map(), raw = new Map();
    for (const [id, en] of entries.SFX) {
      if (en.size < 21) continue; // the name is often shorter than its 9 bytes
      const b = await read(en), d = new DataView(b.buffer);
      let name = ''; for (let i = 20; i < Math.min(29, b.length) && b[i]; i++) name += String.fromCharCode(b[i]);
      name = name.toUpperCase();
      sfx.set(id, { relVol: d.getInt32(0, true), pitch: d.getInt32(4, true), format: d.getInt32(12, true), loopStart: d.getInt32(16, true), raw: name });
      if (!raw.has(name) && entries.RAW.has(name) && entries.RAW.get(name).size > 0) raw.set(name, await read(entries.RAW.get(name)));
    }
    return { sfx, raw };
  }
  // a sound ready to play: 8-bit unsigned samples at the rate its format says (sound.cpp soundRates)
  function sound(id) {
    const d = sfxs.get(+id);
    if (!d || !raws.has(d.raw)) return null;
    const rate = d.format >= 9 && d.format < 13 ? 44100 : d.format >= 5 && d.format < 13 ? 22050 : 11025;
    return { id: +id, name: d.raw, rate, samples: raws.get(d.raw), loopStart: d.loopStart, relVol: d.relVol };
  }

  // ---- keeping them in the browser -----------------------------------------------------------------
  function db() {
    return new Promise((resolve, reject) => {
      const rq = indexedDB.open(DB, 1);
      rq.onupgradeneeded = () => rq.result.createObjectStore(STORE);
      rq.onsuccess = () => resolve(rq.result);
      rq.onerror = () => reject(rq.error);
    });
  }
  async function dbPut(key, value) {
    const d = await db();
    await new Promise((resolve, reject) => { const t = d.transaction(STORE, 'readwrite'); t.objectStore(STORE).put(value, key); t.oncomplete = resolve; t.onerror = () => reject(t.error); });
    d.close();
  }
  async function dbGet(key) {
    const d = await db();
    const v = await new Promise((resolve, reject) => { const rq = d.transaction(STORE).objectStore(STORE).get(key); rq.onsuccess = () => resolve(rq.result); rq.onerror = () => reject(rq.error); });
    d.close();
    return v;
  }

  function changed() { listeners.forEach((f) => { try { f(); } catch (e) {} }); }

  // the files the player picked: ART and RFF files, anything else is ignored
  async function load(fileList, opts) {
    opts = opts || {};
    const files = [...fileList];
    const arts = files.filter((f) => /\.art$/i.test(f.name)).sort((a, b) => a.name.localeCompare(b.name));
    const rff = files.find((f) => /^blood\.rff$/i.test(f.name)) || files.find((f) => /\.rff$/i.test(f.name) && !/^sounds\.rff$/i.test(f.name));
    const srff = files.find((f) => /^sounds\.rff$/i.test(f.name));
    const report = { tiles: 0, palette: false, problems: [] };
    const saved = { arts: [], pal: null, plu: null };
    for (const f of arts) {
      try {
        const buf = await f.arrayBuffer();
        report.tiles += addArt(buf);
        saved.arts.push({ name: f.name.toUpperCase(), buf });
      } catch (e) { report.problems.push(f.name + ': ' + e.message); }
    }
    if (rff) {
      try {
        const r = await readRff(rff);
        palette = r.pal; shades = r.plu; report.palette = true;
        saved.pal = palette; saved.plu = shades;
        for (const [k, v] of r.seq) seqs.set(k, v);
        for (const [k, v] of r.qav) qavs.set(k, v);
        saved.seq = [...r.seq]; saved.qav = [...r.qav];
        report.seqs = r.seq.size; report.qavs = r.qav.size;
      } catch (e) { report.problems.push(rff.name + ': ' + e.message); }
    }
    if (srff) {
      try {
        const r = await readSounds(srff);
        for (const [k, v] of r.sfx) sfxs.set(k, v);
        for (const [k, v] of r.raw) raws.set(k, v);
        report.sounds = r.sfx.size;
        if (opts.keep !== false) await dbPut('sounds', { sfx: [...r.sfx], raw: [...r.raw] });
      } catch (e) { report.problems.push(srff.name + ': ' + e.message); }
    }
    // keep what we have together with what was kept before (not when they come from the game's own storage)
    if (opts.keep !== false) try {
      const old = (await dbGet('game')) || { arts: [] };
      const names = new Set(saved.arts.map((a) => a.name));
      const merged = { arts: old.arts.filter((a) => !names.has(a.name)).concat(saved.arts), pal: saved.pal || old.pal || null, plu: saved.plu || old.plu || null, seq: saved.seq || old.seq || null, qav: saved.qav || old.qav || null };
      await dbPut('game', merged);
    } catch (e) { report.problems.push('Could not keep the files in this browser (' + e.message + ')'); }
    changed();
    return report;
  }

  // The browser game on the same site (/play/, platform/Web) keeps the player's Blood folder in IndexedDB:
  // Emscripten's IDBFS, database "/notblood", store FILE_DATA, keys "/notblood/<path>", values { contents }.
  // Read the ART and RFF files from there, without copying them; null when the game has none here.
  function fromBrowserGame() {
    return new Promise((resolve) => {
      let rq;
      try { rq = indexedDB.open('/notblood', 21); } catch (e) { resolve(null); return; }
      // no such database: don't make one (that would be an empty store for the game)
      rq.onupgradeneeded = () => { try { rq.transaction.abort(); } catch (e) { /* aborting */ } };
      rq.onerror = () => resolve(null);
      rq.onblocked = () => resolve(null);
      rq.onsuccess = () => {
        const d = rq.result;
        if (!d.objectStoreNames.contains('FILE_DATA')) { d.close(); resolve(null); return; }
        const want = (k) => /\/(tiles\d{3}\.art|blood\.rff|sounds\.rff)$/i.test(String(k));
        const t = d.transaction('FILE_DATA'), st = t.objectStore('FILE_DATA'), files = [];
        const kr = st.getAllKeys();
        kr.onsuccess = () => {
          const keys = kr.result.filter(want);
          if (!keys.length) { d.close(); resolve(null); return; }
          let left = keys.length;
          for (const k of keys) {
            const g = st.get(k);
            g.onsuccess = () => {
              const v = g.result, c = v && v.contents;
              if (c && c.length) files.push(new File([c instanceof Uint8Array ? c : new Uint8Array(c)], String(k).split('/').pop().toUpperCase()));
              if (--left === 0) { d.close(); resolve(files.length ? files : null); }
            };
            g.onerror = () => { if (--left === 0) { d.close(); resolve(files.length ? files : null); } };
          }
        };
        kr.onerror = () => { d.close(); resolve(null); };
      };
    });
  }
  // The game files from a zip on the server (the owner's /playnow/blood.zip): only the ART and RFF files are
  // unpacked (stored or deflated, with the browser's own DecompressionStream)
  async function fromZip(buf) {
    const b = new Uint8Array(buf), dv = new DataView(buf);
    let e = -1;
    for (let i = b.length - 22; i >= Math.max(0, b.length - 65557); i--) if (dv.getUint32(i, true) === 0x06054b50) { e = i; break; }
    if (e < 0) throw new Error('not a zip file');
    let n = dv.getUint16(e + 10, true), at = dv.getUint32(e + 16, true);
    const files = [];
    for (let k = 0; k < n && dv.getUint32(at, true) === 0x02014b50; k++) {
      const method = dv.getUint16(at + 10, true), csize = dv.getUint32(at + 20, true), nl = dv.getUint16(at + 28, true), xl = dv.getUint16(at + 30, true), cl = dv.getUint16(at + 32, true), local = dv.getUint32(at + 42, true);
      const name = new TextDecoder().decode(b.subarray(at + 46, at + 46 + nl)), base = name.split('/').pop();
      at += 46 + nl + xl + cl;
      if (!/^(tiles\d{3}\.art|blood\.rff|sounds\.rff)$/i.test(base)) continue;
      const start = local + 30 + dv.getUint16(local + 26, true) + dv.getUint16(local + 28, true), data = b.subarray(start, start + csize);
      let out;
      if (method === 0) out = data;
      else if (method === 8 && typeof DecompressionStream !== 'undefined') out = new Uint8Array(await new Response(new Blob([data]).stream().pipeThrough(new DecompressionStream('deflate-raw'))).arrayBuffer());
      else continue;
      files.push(new File([out], base.toUpperCase()));
    }
    return files;
  }
  async function loadFromUrl(url, onProgress) {
    const r = await fetch(url, { credentials: 'same-origin' });
    if (!r.ok) throw new Error('the server said ' + r.status);
    let buf;
    const total = +r.headers.get('Content-Length') || 0;
    if (r.body && onProgress && total) {
      const parts = []; let got = 0; const rd = r.body.getReader();
      for (;;) { const { done, value } = await rd.read(); if (done) break; parts.push(value); got += value.length; onProgress(got / total); }
      buf = await new Blob(parts).arrayBuffer();
    } else buf = await r.arrayBuffer();
    const files = await fromZip(buf);
    if (!files.length) throw new Error('no TILES*.ART or BLOOD.RFF in it');
    return load(files);
  }
  async function loadFromBrowserGame() {
    const files = await fromBrowserGame();
    if (!files) return null;
    return load(files, { keep: false });
  }

  async function restore() {
    try {
      const g = await dbGet('game');
      if (!g) return false;
      for (const a of g.arts || []) { try { addArt(a.buf); } catch (e) {} }
      if (g.pal) { palette = new Uint8Array(g.pal); shades = g.plu ? new Uint8Array(g.plu) : null; }
      for (const [k, v] of g.seq || []) seqs.set(k, new Uint8Array(v));
      for (const [k, v] of g.qav || []) qavs.set(k, new Uint8Array(v));
      try { const sd = await dbGet('sounds'); if (sd) { for (const [k, v] of sd.sfx || []) sfxs.set(k, v); for (const [k, v] of sd.raw || []) raws.set(k, new Uint8Array(v)); } } catch (e) { /* no sounds kept */ }
      changed();
      return true;
    } catch (e) { return false; }
  }

  async function forget() {
    tiles.clear(); palette = null; shades = null; seqs.clear(); qavs.clear(); sfxs.clear(); raws.clear();
    try { await dbPut('sounds', null); } catch (e) {}
    try { await dbPut('game', null); } catch (e) {}
    changed();
  }

  // SEQ (source/blood/src/seq.h): "SEQ\x1a", version, frames, ticks a frame (120 a second), sound, flags,
  // then 8 bytes a frame: tile (12 bits + 4 more at bit 53), flags, repeats, shade, palette
  const seqCache = new Map(), qavCache = new Map();
  function seq(id) {
    if (seqCache.has(id)) return seqCache.get(id);
    const b = seqs.get(id);
    let out = null;
    if (b && b.length >= 16 && b[0] === 0x53 && b[1] === 0x45 && b[2] === 0x51) {
      const dv = new DataView(b.buffer, b.byteOffset, b.byteLength), n = dv.getInt16(6, true);
      const frames = [];
      for (let i = 0; i < n && 16 + i * 8 + 8 <= b.length; i++) {
        const lo = dv.getUint32(16 + i * 8, true), hi = dv.getUint32(20 + i * 8, true);
        frames.push({
          tile: (lo & 0xfff) | (((hi >>> 21) & 0xf) << 12), transparent: !!(lo & 0x1000), transparent2: !!(lo & 0x2000), blocking: !!(lo & 0x4000),
          xrepeat: (lo >>> 16) & 0xff, yrepeat: lo >>> 24, shade: (hi << 24) >> 24, pal: (hi >>> 8) & 0x1f, trigger: !!(hi & 0x2000),
          invisible: !!(hi & 0x40000), xflip: !!(hi & 0x80000), yflip: !!(hi & 0x100000),
        });
      }
      out = { id, version: dv.getInt16(4, true), ticksPerFrame: Math.max(1, dv.getInt16(8, true)), sound: dv.getInt16(10, true), flags: dv.getInt32(12, true), frames };
    }
    seqCache.set(id, out);
    return out;
  }
  // QAV (source/blood/src/qav.h): weapon animations drawn on the screen (320x200): a 0x24 byte header
  // (frames, ticks a frame, length, x, y), then 204 bytes a frame: callback, sound, and up to 8 tiles
  // (picnum, x, y, z (65536 = full size), stat (rotatesprite flags), shade, palette, angle)
  function qav(id) {
    if (qavCache.has(id)) return qavCache.get(id);
    const b = qavs.get(id);
    let out = null;
    if (b && b.length >= 0x24) {
      const dv = new DataView(b.buffer, b.byteOffset, b.byteLength), n = dv.getInt32(8, true), frames = [];
      for (let i = 0; i < n && 0x24 + i * 204 + 204 <= b.length; i++) {
        const f = 0x24 + i * 204, tl = [];
        for (let k = 0; k < 8; k++) {
          const t = f + 12 + k * 24, picnum = dv.getInt32(t, true);
          if (picnum > 0) tl.push({ picnum, x: dv.getInt32(t + 4, true), y: dv.getInt32(t + 8, true), z: dv.getInt32(t + 12, true), stat: dv.getInt32(t + 16, true), shade: dv.getInt8(t + 20), pal: b[t + 21], angle: dv.getUint16(t + 22, true) });
        }
        frames.push({ callback: dv.getInt32(f, true), sound: dv.getInt32(f + 4, true), tiles: tl });
      }
      out = { id, ticksPerFrame: Math.max(1, dv.getInt32(0xc, true)), duration: dv.getInt32(0x10, true), x: dv.getInt32(0x14, true), y: dv.getInt32(0x18, true), frames };
    }
    qavCache.set(id, out);
    return out;
  }

  // a tile as RGBA (for pictures in the editor), shade 0; null when unknown
  function tileImage(n, maxSize) {
    const t = tiles.get(n);
    if (!t || !palette) return null;
    const step = Math.max(1, Math.ceil(Math.max(t.w, t.h) / (maxSize || 1e9)));
    const w = Math.ceil(t.w / step), h = Math.ceil(t.h / step);
    const img = new ImageData(w, h);
    for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
      const i = t.data[(x * step) * t.h + y * step], o = (y * w + x) * 4;
      if (i === 255) continue; // see-through
      img.data[o] = palette[i * 3]; img.data[o + 1] = palette[i * 3 + 1]; img.data[o + 2] = palette[i * 3 + 2]; img.data[o + 3] = 255;
    }
    return img;
  }

  root.GameFiles = {
    load, restore, forget, fromBrowserGame, loadFromBrowserGame, fromZip, loadFromUrl, addArt, readRff, readSounds, tileImage, seq, qav, sound,
    hasSounds: () => sfxs.size > 0,
    addSounds(r) { for (const [k, v] of r.sfx) sfxs.set(k, v); for (const [k, v] of r.raw) raws.set(k, v); },
    seqIds: () => [...seqs.keys()].sort((a, b) => a - b), qavIds: () => [...qavs.keys()].sort((a, b) => a - b),
    addAnim(type, id, bytes) { (type === 'QAV' ? qavs : seqs).set(id, bytes); (type === 'QAV' ? qavCache : seqCache).delete(id); },
    tile: (n) => tiles.get(n) || null,
    tileCount: () => tiles.size,
    maxTile: () => { let m = -1; tiles.forEach((_, k) => { if (k > m) m = k; }); return m; },
    palette: () => palette,
    shades: () => shades,
    ready: () => !!palette && tiles.size > 0,
    onChange: (f) => listeners.push(f),
  };
})(typeof window !== 'undefined' ? window : this);
