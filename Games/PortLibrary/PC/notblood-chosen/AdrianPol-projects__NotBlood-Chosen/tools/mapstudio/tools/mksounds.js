#!/usr/bin/env node
// Makes lib/sounds.js from data/blood_map_sounds.json (the sound reference: one row per SOUNDS.RFF sound ID
// with a plain-words description, made for agents building maps). node tools/mksounds.js [--check]
'use strict';
const fs = require('fs');
const path = require('path');
const src = path.join(__dirname, '..', 'data', 'blood_map_sounds.json');
const out = path.join(__dirname, '..', 'lib', 'sounds.js');
const rows = JSON.parse(fs.readFileSync(src, 'utf8'));
const cats = [...new Set(rows.map((r) => r.category))];
// [id, name, category index, description, transcript, seconds, loops, same audio as, confidence (H/M/L)]
const list = rows.map((r) => [r.id, r.name, cats.indexOf(r.category), r.description, r.transcript || '', +r.duration_s || 0, r.loops === 'yes' ? 1 : 0, r.same_audio_as === '' ? 0 : +r.same_audio_as || 0, String(r.confidence || '')[0] || '']);
const js = `// Blood's map sounds: made by tools/mksounds.js from data/blood_map_sounds.json, don't edit by hand.
// One entry per sound ID of SOUNDS.RFF that matters for maps: [id, name, category, description, transcript,
// seconds, loops, same audio as, confidence H/M/L]. Weapon, footstep and monster sounds are left out (the game
// plays them itself). The ID is what goes into a sound sprite's data field.
(function (root) {
  'use strict';
  const CATEGORIES = ${JSON.stringify(cats)};
  const LIST = ${JSON.stringify(list).replace(/\],\[/g, '],\n    [')};
  const BY_ID = new Map(LIST.map((e) => [e[0], e]));
  const BY_NAME = new Map(LIST.map((e) => [e[1].toLowerCase(), e]));
  const obj = (e) => e && { id: e[0], name: e[1], category: CATEGORIES[e[2]], description: e[3], transcript: e[4] || undefined, seconds: e[5], loops: !!e[6], same: e[7] || undefined, confidence: { H: 'high', M: 'medium', L: 'low' }[e[8]] };
  const silent = (e) => /^No audio/.test(e[3]);
  // what each kind of sound sprite takes
  const KINDS = {
    ambient: (e) => /Ambient loop|usable as ambient/i.test(CATEGORIES[e[2]]),
    moving: (e) => /MOVING/.test(CATEGORIES[e[2]]),
    stop: (e) => /STOP/.test(CATEGORIES[e[2]]),
    switch: (e) => /Switch/.test(CATEGORIES[e[2]]),
    effect: (e) => !/voice|announcer|taunt|Caleb/i.test(CATEGORIES[e[2]]),
    voice: (e) => /voice|announcer|taunt|Caleb/i.test(CATEGORIES[e[2]]),
  };
  // words: every word must be in the name, category, description or transcript; or an ID or name
  function search(q, kind) {
    const s = String(q == null ? '' : q).trim().toLowerCase();
    let list = LIST.filter((e) => !silent(e) && (!kind || !KINDS[kind] || KINDS[kind](e)));
    if (!s) return list.map(obj);
    if (/^\\d+$/.test(s)) return list.filter((e) => e[0] === +s).map(obj);
    const words = s.split(/[\\s,]+/).filter(Boolean);
    const text = (e) => (e[1] + ' ' + CATEGORIES[e[2]] + ' ' + e[3] + ' ' + e[4]).toLowerCase();
    // whole words, or the start of one ("drip" finds "drips", "rain" doesn't find "train")
    const res = words.map((w) => new RegExp('(^|[^a-z0-9])' + w.replace(/[^a-z0-9']/g, '')));
    const hits = list.filter((e) => res.every((r) => r.test(text(e))));
    // the surest first: the name says it, high confidence, then long enough to loop well
    const score = (e) => (words.some((w) => e[1].toLowerCase().includes(w)) ? 4 : 0) + ({ H: 2, M: 1 }[e[8]] || 0) + (e[6] ? 1 : 0);
    return hits.sort((a, b) => score(b) - score(a) || a[0] - b[0]).map(obj);
  }
  // one sound for a script value: an ID, a name like "SLABMOVE", or words like "rain" (the best match of that kind)
  function pick(v, kind) {
    if (v === undefined || v === null || v === '' || v === 0 || v === false) return { id: 0 };
    if (typeof v === 'number' || /^\\s*\\d+\\s*$/.test(String(v))) {
      const id = Math.round(+v), e = BY_ID.get(id);
      return { id, sound: obj(e), warning: e && silent(e) ? \`sound \${id} (\${e[1]}) has no audio in SOUNDS.RFF\` : undefined };
    }
    const byName = BY_NAME.get(String(v).trim().toLowerCase());
    if (byName) return { id: byName[0], sound: obj(byName), warning: silent(byName) ? \`sound \${byName[1]} has no audio in SOUNDS.RFF\` : undefined };
    const hits = search(v, kind);
    if (!hits.length) return { id: null, suggestions: search(String(v).split(/\\s+/)[0], kind).slice(0, 4) };
    return { id: hits[0].id, sound: hits[0] };
  }
  const api = { CATEGORIES, LIST, get: (id) => obj(BY_ID.get(+id) || BY_NAME.get(String(id).toLowerCase())), search, pick, silent: (id) => { const e = BY_ID.get(+id); return !!(e && silent(e)); }, KINDS: Object.keys(KINDS) };
  if (typeof module !== 'undefined' && module.exports) module.exports = api;
  else root.MSSounds = api;
})(typeof window !== 'undefined' ? window : this);
`;
if (process.argv.includes('--check')) {
  if (!fs.existsSync(out) || fs.readFileSync(out, 'utf8') !== js) { console.error('lib/sounds.js is out of date: run node tools/mksounds.js'); process.exit(1); }
  console.log('lib/sounds.js is up to date');
} else { fs.writeFileSync(out, js); console.log(`wrote lib/sounds.js: ${list.length} sounds, ${cats.length} categories`); }
