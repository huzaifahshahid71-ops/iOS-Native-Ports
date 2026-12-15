// Map Studio for Node: the steps the command line (bin/msmap.js) and the MCP server (bin/msmap-mcp.js) share.
'use strict';
const fs = require('fs');
const path = require('path');
const C = require('./compile.js');
const K = require('./check.js');
const V = require('./validate.js');
const TV = require('./topview.js');
const T = require('./textures.js');
const B = require('./blood.js');
const TP = require('./templates.js');
const MF = require('../../mapeditor/mapfile.js');

// a map script from text, with a clear message for the usual JSON slips
function parseScript(text, where) {
  try { return JSON.parse(text); } catch (e) {
    const m = /position (\d+)/.exec(e.message);
    let hint = '';
    if (m) {
      const pos = +m[1], before = text.slice(0, pos), line = before.split('\n').length, col = pos - before.lastIndexOf('\n');
      hint = ` (line ${line}, column ${col}: "${text.slice(Math.max(0, pos - 20), pos + 20).replace(/\n/g, ' ')}")`;
    }
    const tips = /,\s*[}\]]/.test(text) ? ' A comma before } or ] is not allowed in JSON.' : /\/\//.test(text) ? ' JSON has no // comments.' : '';
    throw new Error(`${where || 'the script'} is not valid JSON: ${e.message}${hint}.${tips}`);
  }
}

// build a script: compile, check, and (if asked) write the map and a top view
function build(script, opts) {
  opts = opts || {};
  const r = C.compile(script, { keepGoing: !!opts.keepGoing });
  const res = { ok: r.ok, report: r.report, summary: r.summary, map: r.map, compiler: r.compiler, check: null, files: [] };
  if (r.map) {
    res.check = K.check(r.map, { mode: r.compiler.mode, names: r.summary.names, skip: new Set(r.summary.windows), strict: true });
    if (res.check.problems.some((p) => p.level === 'error')) res.ok = false;
    if (opts.out) { fs.writeFileSync(opts.out, MF.writeMap(r.map)); res.files.push(opts.out); }
    if (opts.svg) { fs.writeFileSync(opts.svg, TV.svg(r.map, { labels: r.summary.rooms, width: opts.width || 1600 })); res.files.push(opts.svg); }
  }
  return res;
}

function reportText(res) {
  const lines = [];
  const rep = res.report ? res.report.text() : '';
  if (rep) lines.push(rep);
  if (res.check) { const t = K.text({ problems: res.check.problems.filter((p) => !(res.report && p.level === 'note' && false)) }); if (t) lines.push(t); }
  const s = res.summary || {}, st = (res.check && res.check.stats) || {};
  if (res.map) lines.push(`${res.ok ? 'OK' : 'NOT OK'}: ${s.sectors} sectors, ${s.walls} walls, ${s.sprites} sprites; ${Object.keys(s.rooms || {}).length} rooms, ${Object.keys(s.doors || {}).length} doors/openings; ${st.weapons || 0} weapons, ${st.monsters || 0} monsters, ${s.secrets || 0} secrets; ${st.reachable != null ? `Caleb can reach ${st.reachable}/${s.sectors} sectors` : 'no player start, so reaching was not checked'}`);
  else lines.push('NOT OK: no map was made');
  for (const f of res.files || []) lines.push(`wrote ${f}`);
  return lines.join('\n');
}

function asJson(res) {
  const pick = (m) => ({ level: m.level, at: m.at, message: m.message, hint: m.hint });
  const all = [].concat(res.report ? res.report.errors.concat(res.report.warnings, res.report.notes) : [], res.check ? res.check.problems : []).map(pick);
  return {
    ok: res.ok, errors: all.filter((m) => m.level === 'error'), warnings: all.filter((m) => m.level === 'warning'), notes: all.filter((m) => m.level === 'note'),
    summary: res.summary ? { sectors: res.summary.sectors, walls: res.summary.walls, sprites: res.summary.sprites, secrets: res.summary.secrets, start: res.summary.start, skyHeight: res.summary.skyHeight, rooms: res.summary.rooms, doors: res.summary.doors } : null,
    stats: res.check ? res.check.stats : null, files: res.files,
  };
}

function readMapFile(file) { return MF.parseMap(new Uint8Array(fs.readFileSync(file))); }

// check a .MAP file or a script
function checkFile(file, opts) {
  opts = opts || {};
  if (/\.json$/i.test(file)) return build(parseScript(fs.readFileSync(file, 'utf8'), file), opts);
  const map = readMapFile(file);
  const mode = opts.mode || (map.sprites.filter((s) => s.type === 2).length >= 2 ? 'bloodbath' : 'single');
  const check = K.check(map, { mode });
  const secrets = map.sectors.filter((q) => q.ext && q.ext.txID === 2).length + map.sprites.filter((q) => q.ext && q.ext.txID === 2).length + map.walls.filter((q) => q.ext && q.ext.txID === 2).length;
  return { ok: !check.problems.some((p) => p.level === 'error'), map, check, summary: { sectors: map.sectors.length, walls: map.walls.length, sprites: map.sprites.length, secrets }, files: [] };
}

// lists
function textures(q) { return q ? T.search(q) : T.LIST.map(([name, tile, cat, desc]) => ({ name, tile, cat, desc })); }
const SND = require('./sounds.js');
// sounds by words, optionally of one kind: ambient, moving, stop, switch, effect, voice
function sounds(q, kind) { return SND.search(q, kind); }
function things(q) {
  const all = B.THINGS.map((t) => ({ name: t.name, also: t.names.slice(1), type: t.type, group: t.group, tile: t.tile }));
  if (!q) return all;
  const w = String(q).toLowerCase().split(/\s+/);
  return all.filter((t) => w.every((x) => [t.name, ...t.also, t.group].join(' ').toLowerCase().includes(x)));
}
function templates(q) {
  const all = TP.list();
  if (!q) return all;
  const w = String(q).toLowerCase().split(/\s+/);
  return all.filter((t) => w.every((x) => [t.name, ...t.aliases, t.group, t.desc].join(' ').toLowerCase().includes(x)));
}
function templateParts(name) {
  try {
    const out = TP.expand(name, {}, { id: 'X', anchor: [0, 0], theme: T.THEMES.castle, themeName: 'castle', mode: 'bloodbath' });
    const ids = (out.rooms || []).map((r) => r.id).filter((id) => id && id !== 'X').map((id) => id.replace(/^X\./, '<id>.'));
    const conns = (out.connections || []).map((c) => c.id).filter(Boolean).map((id) => id.replace(/^X\./, '<id>.'));
    return { rooms: ids, connections: conns };
  } catch (e) { return { rooms: [], connections: [] }; }
}
function templateText(t) {
  const parts = templateParts(t.name);
  const opts = Object.entries(t.options).map(([k, v]) => `    "${k}": ${JSON.stringify(v.default)}  -- ${v.what}`).join('\n');
  return `${t.name} (${t.group})${t.aliases.length ? ' also: ' + t.aliases.join(', ') : ''}\n  ${t.desc}\n  options:\n${opts || '    (none)'}\n` +
    (parts.rooms.length ? `  rooms: <id> (the main room), ${parts.rooms.join(', ')}\n` : '') +
    (parts.connections.length ? `  doors and openings: ${parts.connections.join(', ')}\n` : '') +
    (t.free ? '  place: needs no position; it works in the rooms you name\n' : '  place: "at": [x, y] (north-west corner), "center", "in": "room" (+ "place": "ne"...), or "east_of": "room"; "facing": "east" turns it\n');
}

function guide() { return fs.readFileSync(path.join(__dirname, '..', 'AGENTS.md'), 'utf8'); }

const EXAMPLES = path.join(__dirname, '..', 'examples');
function examples() { return fs.readdirSync(EXAMPLES).filter((f) => f.endsWith('.json')).map((f) => f.replace(/\.json$/, '')); }
function example(name) { return fs.readFileSync(path.join(EXAMPLES, name + '.json'), 'utf8'); }

module.exports = { parseScript, build, reportText, asJson, readMapFile, checkFile, textures, things, templates, sounds, SND, templateText, templateParts, guide, examples, example, C, K, V, TV, T, B, TP, MF };
